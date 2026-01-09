#pragma once
#include <windows.h>
#include <string>

class AntiDebug {
public:
    static bool IsDebuggerPresent();
    static bool CheckHardwareBreakpoints();
    static void ErasePEHeader(HMODULE module);
    static void HideThread(HANDLE thread);
    static std::string XorString(const std::string& str, char key);
};