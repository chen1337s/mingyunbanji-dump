#include <windows.h>
#include <cstdio>

// Real system DLL handle (System32\xinput1_4.dll)
static HMODULE g_real = nullptr;

// Always resolve the real system copy by absolute path so our proxy is never re-loaded.
static HMODULE LoadRealXInput() {
    if (g_real) return g_real;
    char sysDir[MAX_PATH] = {0};
    GetSystemDirectoryA(sysDir, MAX_PATH);
    char path[MAX_PATH] = {0};
    sprintf_s(path, "%s\\xinput1_4.dll", sysDir);
    g_real = LoadLibraryA(path);
    return g_real;
}

template <typename T>
static T Resolve(const char* name, WORD ordinal) {
    HMODULE h = LoadRealXInput();
    if (!h) return nullptr;
    if (name) {
        if (auto p = GetProcAddress(h, name)) return reinterpret_cast<T>(p);
    }
    return reinterpret_cast<T>(GetProcAddress(h, MAKEINTRESOURCEA(ordinal)));
}

// Forwarded exports. Names/ordinals are declared in src/xinput1_4.def.
extern "C" {

void WINAPI XInputEnable(BOOL enable) {
    using fn = void(WINAPI*)(BOOL);
    if (auto p = Resolve<fn>("XInputEnable", 5)) p(enable);
}

DWORD WINAPI XInputGetState(DWORD dwUserIndex, void* pState) {
    using fn = DWORD(WINAPI*)(DWORD, void*);
    if (auto p = Resolve<fn>("XInputGetState", 2)) return p(dwUserIndex, pState);
    return 1167; // ERROR_DEVICE_NOT_CONNECTED
}

DWORD WINAPI XInputSetState(DWORD dwUserIndex, void* pVibration) {
    using fn = DWORD(WINAPI*)(DWORD, void*);
    if (auto p = Resolve<fn>("XInputSetState", 3)) return p(dwUserIndex, pVibration);
    return 1167;
}

DWORD WINAPI XInputGetCapabilities(DWORD dwUserIndex, DWORD dwFlags, void* pCapabilities) {
    using fn = DWORD(WINAPI*)(DWORD, DWORD, void*);
    if (auto p = Resolve<fn>("XInputGetCapabilities", 4)) return p(dwUserIndex, dwFlags, pCapabilities);
    return 1167;
}

DWORD WINAPI XInputGetBatteryInformation(DWORD dwUserIndex, BYTE devType, void* pBatteryInformation) {
    using fn = DWORD(WINAPI*)(DWORD, BYTE, void*);
    if (auto p = Resolve<fn>("XInputGetBatteryInformation", 7)) return p(dwUserIndex, devType, pBatteryInformation);
    return 1167;
}

DWORD WINAPI XInputGetKeystroke(DWORD dwUserIndex, DWORD dwReserved, void* pKeystroke) {
    using fn = DWORD(WINAPI*)(DWORD, DWORD, void*);
    if (auto p = Resolve<fn>("XInputGetKeystroke", 8)) return p(dwUserIndex, dwReserved, pKeystroke);
    return 1167;
}

DWORD WINAPI XInputGetAudioDeviceIds(DWORD dwUserIndex, LPWSTR pRenderDeviceId, UINT* pRenderCount, LPWSTR pCaptureDeviceId, UINT* pCaptureCount) {
    using fn = DWORD(WINAPI*)(DWORD, LPWSTR, UINT*, LPWSTR, UINT*);
    if (auto p = Resolve<fn>("XInputGetAudioDeviceIds", 10)) return p(dwUserIndex, pRenderDeviceId, pRenderCount, pCaptureDeviceId, pCaptureCount);
    return 1167;
}

// Ordinal-only exports (100..109) kept for ABI completeness.
DWORD WINAPI XInputOrdinal100() { using fn = DWORD(WINAPI*)(); if (auto p = Resolve<fn>(nullptr, 100)) return p(); return 0; }
DWORD WINAPI XInputOrdinal101() { using fn = DWORD(WINAPI*)(); if (auto p = Resolve<fn>(nullptr, 101)) return p(); return 0; }
DWORD WINAPI XInputOrdinal102() { using fn = DWORD(WINAPI*)(); if (auto p = Resolve<fn>(nullptr, 102)) return p(); return 0; }
DWORD WINAPI XInputOrdinal103() { using fn = DWORD(WINAPI*)(); if (auto p = Resolve<fn>(nullptr, 103)) return p(); return 0; }
DWORD WINAPI XInputOrdinal104() { using fn = DWORD(WINAPI*)(); if (auto p = Resolve<fn>(nullptr, 104)) return p(); return 0; }
DWORD WINAPI XInputOrdinal108() { using fn = DWORD(WINAPI*)(); if (auto p = Resolve<fn>(nullptr, 108)) return p(); return 0; }
DWORD WINAPI XInputOrdinal109() { using fn = DWORD(WINAPI*)(); if (auto p = Resolve<fn>(nullptr, 109)) return p(); return 0; }

} // extern "C"
