#include <iostream>
#include <string>
#include "injector.h"
#include "antidebug.h"
#include "manual_mapper.h"
#include "process_hollower.h"
#include "nt_types.h"

// Initialize in main
pNtQueryInformationProcess NtQueryInformationProcess = nullptr;
pNtUnmapViewOfSection NtUnmapViewOfSection = nullptr;

int main(int argc, char* argv[]) {
    // Initialize function pointers
    NtQueryInformationProcess = (pNtQueryInformationProcess)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryInformationProcess");
    NtUnmapViewOfSection = (pNtUnmapViewOfSection)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtUnmapViewOfSection");

    if (argc < 4) {
        std::cout << "Usage: injector.exe <mode> <process_name> <dll_path>" << std::endl;
        std::cout << "Modes: inject (manual map), hollow (process hollowing)" << std::endl;
        return 1;
    }

    std::string mode = argv[1];
    std::string processName = argv[2];
    std::string dllPath = argv[3];

    // Anti-debug checks
    if (AntiDebug::IsDebuggerPresent()) {
        std::cout << "Debugger detected!" << std::endl;
        return 1;
    }

    if (mode == "inject") {
        Injector injector;
        DWORD pid = injector.FindProcessId(processName);
        if (pid == 0) {
            std::cout << "Process not found!" << std::endl;
            return 1;
        }
        std::cout << "Found process " << processName << " with PID: " << pid << std::endl;

        std::cout << "Attempting to inject DLL: " << dllPath << std::endl;
        if (injector.BasicInject(pid, dllPath)) {
            std::cout << "DLL injected successfully!" << std::endl;
        } else {
            std::cout << "Injection failed!" << std::endl;
            std::cout << "GetLastError: " << GetLastError() << std::endl;
        }
    } else if (mode == "hollow") {
        if (ProcessHollower::HollowProcess(processName, dllPath)) {
            std::cout << "Process hollowed successfully!" << std::endl;
        } else {
            std::cout << "Process hollowing failed!" << std::endl;
        }
    } else {
        std::cout << "Invalid mode!" << std::endl;
        return 1;
    }

    return 0;
}