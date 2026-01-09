#pragma once
#include <windows.h>
#include <string>

class Injector {
public:
    Injector();
    ~Injector();

    bool InjectDLL(DWORD processId, const std::string& dllPath);
    bool BasicInject(DWORD processId, const std::string& dllPath);
    DWORD FindProcessId(const std::string& processName);

private:
    // No private members
};