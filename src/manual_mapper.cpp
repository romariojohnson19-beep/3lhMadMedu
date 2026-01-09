#include "manual_mapper.h"
#include <fstream>
#include <iostream>

bool ManualMapper::MapDLL(DWORD processId, const std::string& dllPath) {
    std::cout << "Reading DLL file..." << std::endl;
    DWORD fileSize;
    BYTE* dllData = ReadFileToMemory(dllPath, fileSize);
    if (!dllData) {
        std::cout << "Failed to read DLL file" << std::endl;
        return false;
    }
    std::cout << "DLL file read successfully, size: " << fileSize << " bytes" << std::endl;

    IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)dllData;
    IMAGE_NT_HEADERS* ntHeader = (IMAGE_NT_HEADERS*)(dllData + dosHeader->e_lfanew);
    std::cout << "Parsed PE headers" << std::endl;

    HANDLE process = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    if (!process) {
        std::cout << "Failed to open process" << std::endl;
        delete[] dllData;
        return false;
    }
    std::cout << "Opened target process" << std::endl;

    std::cout << "Mapping sections..." << std::endl;
    if (!MapSections(process, dllData, ntHeader)) {
        std::cout << "Failed to map sections" << std::endl;
        CloseHandle(process);
        delete[] dllData;
        return false;
    }
    std::cout << "Sections mapped successfully" << std::endl;

    std::cout << "Resolving imports..." << std::endl;
    if (!ResolveImports(process, dllData, ntHeader)) {
        std::cout << "Failed to resolve imports" << std::endl;
        CloseHandle(process);
        delete[] dllData;
        return false;
    }
    std::cout << "Imports resolved successfully" << std::endl;

    std::cout << "Calling entry point..." << std::endl;
    if (!CallEntryPoint(process, dllData, ntHeader)) {
        std::cout << "Failed to call entry point" << std::endl;
        CloseHandle(process);
        delete[] dllData;
        return false;
    }
    std::cout << "Entry point called successfully" << std::endl;

    CloseHandle(process);
    delete[] dllData;
    return true;
}

BYTE* ManualMapper::ReadFileToMemory(const std::string& filePath, DWORD& fileSize) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) return nullptr;

    fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    BYTE* buffer = new BYTE[fileSize];
    file.read((char*)buffer, fileSize);
    file.close();

    return buffer;
}

bool ManualMapper::MapSections(HANDLE process, BYTE* dllData, IMAGE_NT_HEADERS* ntHeader) {
    LPVOID baseAddr = (LPVOID)ntHeader->OptionalHeader.ImageBase;
    SIZE_T imageSize = ntHeader->OptionalHeader.SizeOfImage;

    std::cout << "Preferred base: 0x" << std::hex << baseAddr << ", Image size: " << std::dec << imageSize << std::endl;

    // Try to allocate at preferred base
    LPVOID allocatedAddr = VirtualAllocEx(process, baseAddr, imageSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!allocatedAddr) {
        std::cout << "Preferred base allocation failed, trying anywhere..." << std::endl;
        // If preferred base fails, allocate anywhere
        allocatedAddr = VirtualAllocEx(process, NULL, imageSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
        if (!allocatedAddr) {
            std::cout << "Allocation failed, GetLastError: " << GetLastError() << std::endl;
            return false;
        }

        std::cout << "Allocated at: 0x" << std::hex << allocatedAddr << std::endl;
        // Handle relocations if base changed
        if (!ApplyRelocations(dllData, ntHeader, (ULONGLONG)allocatedAddr)) {
            std::cout << "Relocations failed" << std::endl;
            return false;
        }
    } else {
        std::cout << "Allocated at preferred base: 0x" << std::hex << allocatedAddr << std::endl;
    }

    // Map headers
    std::cout << "Writing headers..." << std::endl;
    if (!WriteProcessMemory(process, allocatedAddr, dllData, ntHeader->OptionalHeader.SizeOfHeaders, NULL)) {
        std::cout << "WriteProcessMemory for headers failed, GetLastError: " << GetLastError() << std::endl;
        return false;
    }

    // Map sections
    std::cout << "Writing sections..." << std::endl;
    IMAGE_SECTION_HEADER* sectionHeader = IMAGE_FIRST_SECTION(ntHeader);
    for (int i = 0; i < ntHeader->FileHeader.NumberOfSections; i++) {
        if (sectionHeader->SizeOfRawData > 0) {
            LPVOID sectionAddr = (LPVOID)((ULONGLONG)allocatedAddr + sectionHeader->VirtualAddress);
            if (!WriteProcessMemory(process, sectionAddr, dllData + sectionHeader->PointerToRawData, sectionHeader->SizeOfRawData, NULL)) {
                std::cout << "WriteProcessMemory for section " << i << " failed, GetLastError: " << GetLastError() << std::endl;
                return false;
            }
        }
        sectionHeader++;
    }

    std::cout << "All sections mapped successfully" << std::endl;
    return true;
}

bool ManualMapper::ApplyRelocations(BYTE* dllData, IMAGE_NT_HEADERS* ntHeader, ULONGLONG newBase) {
    // TODO: Implement relocations properly
    std::cout << "Skipping relocations for now" << std::endl;
    return true;
}

bool ManualMapper::ResolveImports(HANDLE process, BYTE* dllData, IMAGE_NT_HEADERS* ntHeader) {
    IMAGE_DATA_DIRECTORY importDir = ntHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (importDir.Size == 0) {
        std::cout << "No imports" << std::endl;
        return true;
    }

    std::cout << "Import dir RVA: 0x" << std::hex << importDir.VirtualAddress << ", Size: " << std::dec << importDir.Size << std::endl;

    IMAGE_IMPORT_DESCRIPTOR* importDesc = (IMAGE_IMPORT_DESCRIPTOR*)(dllData + importDir.VirtualAddress);

    for (; importDesc->Name; importDesc++) {
        char* dllName = (char*)(dllData + importDesc->Name);
        std::cout << "Importing from: " << dllName << std::endl;
        
        HMODULE hModule = LoadLibraryA(dllName); // Load in local process for addresses
        if (!hModule) {
            std::cout << "Failed to load " << dllName << std::endl;
            continue;
        }

        IMAGE_THUNK_DATA* thunk = (IMAGE_THUNK_DATA*)(dllData + importDesc->OriginalFirstThunk);
        IMAGE_THUNK_DATA* funcThunk = (IMAGE_THUNK_DATA*)(dllData + importDesc->FirstThunk);

        for (; thunk->u1.AddressOfData; thunk++, funcThunk++) {
            if (thunk->u1.Ordinal & IMAGE_ORDINAL_FLAG) {
                // Ordinal import
                funcThunk->u1.Function = (ULONGLONG)GetProcAddress(hModule, (LPCSTR)(thunk->u1.Ordinal & 0xFFFF));
            } else {
                // Name import
                IMAGE_IMPORT_BY_NAME* importByName = (IMAGE_IMPORT_BY_NAME*)(dllData + thunk->u1.AddressOfData);
                funcThunk->u1.Function = (ULONGLONG)GetProcAddress(hModule, importByName->Name);
            }
        }
    }
    std::cout << "Imports resolved" << std::endl;
    return true;
}

bool ManualMapper::CallEntryPoint(HANDLE process, BYTE* dllData, IMAGE_NT_HEADERS* ntHeader) {
    if (!ntHeader->OptionalHeader.AddressOfEntryPoint) return true;

    LPVOID entryPoint = (LPVOID)(dllData + ntHeader->OptionalHeader.AddressOfEntryPoint);

    // Create remote thread to call DllMain
    HANDLE hThread = CreateRemoteThread(process, NULL, 0, (LPTHREAD_START_ROUTINE)entryPoint, dllData, 0, NULL);
    if (!hThread) return false;

    WaitForSingleObject(hThread, INFINITE);
    CloseHandle(hThread);
    return true;
}