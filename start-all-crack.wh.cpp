// ==WindhawkMod==
// @id              startallcrack
// @name            StartAllCrack
// @description     We're SO back
// @version         0.1
// @author          Gabriela Cristei
// @github          https://github.com/cristeigabriela
// @include         explorer.exe
// @include         StartAllBackCfg.exe
// ==/WindhawkMod==

#include <windows.h>

using StartAllBackX64_102_t = UINT64(__fastcall*)(DWORD*);
StartAllBackX64_102_t pOriginal;
UINT64 __fastcall StartAllBackX64_102(DWORD* faaak) {
    // Make sure we don't get the welcome prompt every single time.
    // 0 - no prompt.
    // 3 - already has been welcomed.
    *faaak = 3;

    // Tricks the app into thinking that it succesfully validated our activation data.
    return 1;
}

using StartAllBackX64_101_t = BYTE(*)();
StartAllBackX64_101_t pOriginal2;
BYTE StartAllBackX64_101() {
    // Only gets called if Ordinal 102 fails to check if we're within trial period.
    return 0;
}

// The mod is being initialized, load settings, hook functions, and do other
// initialization stuff if required.
BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    int n = 0;
    HMODULE StartAllBackX64 = nullptr;
    while (n < 100) {
        StartAllBackX64 = GetModuleHandleW(L"StartAllBackX64");
        if (StartAllBackX64 == NULL) {
            // NOTE(gabriela): StartAllBackCfg.exe takes a while to load StartAllBackX64
            // Increasing the waiting time would make our hook miss, but not repeating at all
            // would make us miss it being injected.
            // It would be a lot smarter to just hook LoadLibraryExW.
            Sleep(1);
        } else {
            Wh_Log(L"Found StartIsBack...");
            break;
        }
    }

    // Hook Ordinal 101 and 102.

    auto StartAllBackX64_102_Addr = GetProcAddress(
        StartAllBackX64,
        MAKEINTRESOURCEA(102)
    );
    Wh_SetFunctionHook((void*)StartAllBackX64_102_Addr, (void*)StartAllBackX64_102,
                       (void**)&pOriginal);

                       
    auto StartAllBackX64_101_Addr = GetProcAddress(
        StartAllBackX64,
        MAKEINTRESOURCEA(101)
    );
    Wh_SetFunctionHook((void*)StartAllBackX64_101_Addr, (void*)StartAllBackX64_101,
                       (void**)&pOriginal2);

    return TRUE;
}

// The mod is being unloaded, free all allocated resources.
void Wh_ModUninit() {
    Wh_Log(L"Uninit");
}
