#include "antidebug.h"

bool AntiDebug::IsDebuggerPresent() {
    return ::IsDebuggerPresent();
}

bool AntiDebug::CheckHardwareBreakpoints() {
    CONTEXT ctx = {0};
    ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    if (GetThreadContext(GetCurrentThread(), &ctx)) {
        return ctx.Dr0 || ctx.Dr1 || ctx.Dr2 || ctx.Dr3;
    }
    return false;
}

void AntiDebug::ErasePEHeader(HMODULE module) {
    DWORD oldProtect;
    VirtualProtect(module, 0x1000, PAGE_READWRITE, &oldProtect);
    memset(module, 0, 0x1000);
    VirtualProtect(module, 0x1000, oldProtect, &oldProtect);
}

void AntiDebug::HideThread(HANDLE thread) {
    // Implement thread hiding if needed
}

std::string AntiDebug::XorString(const std::string& str, char key) {
    std::string result = str;
    for (size_t i = 0; i < str.size(); ++i) {
        result[i] ^= key;
    }
    return result;
}