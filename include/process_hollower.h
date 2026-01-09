#pragma once
#include <windows.h>
#include <string>

class ProcessHollower {
public:
    static bool HollowProcess(const std::string& targetExe, const std::string& dllPath);
private:
    static bool CreateSuspendedProcess(const std::string& exePath, PROCESS_INFORMATION& pi);
    static bool UnmapProcessMemory(HANDLE process);
    static bool MapDLLIntoProcess(HANDLE process, const std::string& dllPath);
    static bool ResumeProcess(PROCESS_INFORMATION& pi);
};