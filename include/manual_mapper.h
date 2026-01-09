#pragma once
#include <windows.h>
#include <winnt.h>
#include <string>

class ManualMapper {
public:
    static bool MapDLL(DWORD processId, const std::string& dllPath);
private:
    static BYTE* ReadFileToMemory(const std::string& filePath, DWORD& fileSize);
    static bool MapSections(HANDLE process, BYTE* dllData, IMAGE_NT_HEADERS* ntHeader);
    static bool ApplyRelocations(BYTE* dllData, IMAGE_NT_HEADERS* ntHeader, ULONGLONG newBase);
    static bool ResolveImports(HANDLE process, BYTE* dllData, IMAGE_NT_HEADERS* ntHeader);
    static bool CallEntryPoint(HANDLE process, BYTE* dllData, IMAGE_NT_HEADERS* ntHeader);
};