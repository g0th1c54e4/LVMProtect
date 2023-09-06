#include <Windows.h>
#include "[Stub]x32Hook.h"
#include "[Stub]basic_define.h"
typedef BOOL(WINAPI* VIRTUALPROTECT)(
	LPVOID lpAddress,
	SIZE_T dwSize,
	DWORD  flNewProtect,
	PDWORD lpflOldProtect
	);
extern VIRTUALPROTECT _VirtualProtect;

BOOL x32hook::InstallHook(LPVOID lpHookAddress, LPVOID CallBack) {
	if (bIsHooked == TRUE) { return FALSE; }
	if (_VirtualProtect(lpHookAddress, HOOKSIZE, PAGE_EXECUTE_READWRITE, &dwOldProtect) == FALSE) { return FALSE; }
	Memcpy(OldCode, lpHookAddress, HOOKSIZE);
	HookCode[0] = 0xE9;
	*(DWORD*)(HookCode + 1) = (DWORD)CallBack - (DWORD)lpHookAddress - HOOKSIZE;
	Memcpy(lpHookAddress, HookCode, HOOKSIZE);
	bIsHooked = TRUE;
	lpAddress = lpHookAddress;
	return TRUE;
}

BOOL x32hook::UninstallHook() {
	if (bIsHooked == FALSE) { return FALSE; }
	DWORD dwOldProtect = 0;
	if (_VirtualProtect(lpAddress, HOOKSIZE, dwOldProtect, &dwOldProtect) == FALSE) { return FALSE; }
	Memcpy(lpAddress, OldCode, HOOKSIZE);
	bIsHooked = FALSE;
	lpAddress = 0;
	return TRUE;
}

BOOL x32hook::SuspendHook() {
	if (bIsHooked == FALSE) { return FALSE; }
	Memcpy(lpAddress, OldCode, HOOKSIZE);
	return TRUE;
}

BOOL x32hook::ResumeHook() {
	if (bIsHooked == FALSE) { return FALSE; }
	Memcpy(lpAddress, HookCode, HOOKSIZE);
	return TRUE;
}

LPVOID x32hook::GetOrigionAddress() {
	return lpAddress;
}