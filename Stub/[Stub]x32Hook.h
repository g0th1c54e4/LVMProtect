#ifndef _LVMPROTECT_STUB_X32HOOK
#define _LVMPROTECT_STUB_X32HOOK

#include <Windows.h>

class x32hook {
public:
	BOOL InstallHook(LPVOID lpHookAddress, LPVOID CallBack);
	BOOL UninstallHook();
	BOOL SuspendHook();
	BOOL ResumeHook();
	LPVOID GetOrigionAddress();
private:
	BOOL bIsHooked;
	CONST static UINT HOOKSIZE = 5U;
	BYTE OldCode[HOOKSIZE];
	BYTE HookCode[HOOKSIZE];
	LPVOID lpAddress;
	DWORD dwOldProtect;
};

#endif