#ifndef _LVMPROTECT_STUB_MAIN
#define _LVMPROTECT_STUB_MAIN

#include <Windows.h>

#ifdef _WIN64
extern "C" {
	SHARE_INFO share_info = { 0 };
}
#else
SHARE_INFO share_info = { 0 };
#endif

HMODULE g_hCurrentModuleHandle = 0;
extern VOID WINAPI VMInit();



#endif