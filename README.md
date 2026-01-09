# 3leghorse Advanced Injector

An advanced DLL injector with anti-detection and evasion features for GTA V.

## Features
- Manual DLL mapping (avoids LoadLibrary detection)
- Anti-debugging checks (debugger presence, hardware breakpoints)
- PE header erasure for stealth
- Import resolution and relocation handling
- String obfuscation (XOR encryption)
- Entry point calling (DllMain execution)
- **Process Hollowing**: Replace legitimate processes with injected DLL

## Build Instructions
1. Install Visual Studio with C++ workload.
2. Run CMake: `cmake -S . -B build -G "Visual Studio 18 2026"`
3. Build: `cmake --build build --config Release`

## Usage
Run as administrator:
```
# Manual mapping injection
injector.exe inject GTA5.exe C:\path\to\3leghorse.dll

# Process hollowing (more stealthy)
injector.exe hollow C:\path\to\legit.exe C:\path\to\3leghorse.dll
```

## Advanced Features
- **Manual Mapping**: Maps DLL directly into process memory without standard APIs.
- **Process Hollowing**: Creates a suspended legitimate process, unmaps its memory, injects DLL, and resumes—appears as normal process.
- **Evasion**: Includes anti-debug, header erasure, and obfuscation.
- **Relocations**: Handles DLL base address changes automatically.

## Warning
Use at your own risk. While more stealthy than basic injectors, advanced detection methods may still identify injection. Test in safe environments first.