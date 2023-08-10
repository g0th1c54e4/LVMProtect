#ifndef _LVMPROTECT_STUB_DEFINE
#define _LVMPROTECT_STUB_DEFINE

#include <Windows.h>

#ifdef _WIN64
extern "C" {
    VOID WINAPI APIInit();
    VOID WINAPI Call_Entry();
}
#else
VOID WINAPI APIInit();
VOID WINAPI Call_Entry();
#endif
//APIInit()：API动态初始化
//Call_Entry()：用户代码

BOOL WINAPI StringCmp(LPCSTR lpStr1, LPCSTR lpStr2);
//自写的字符串比较，有更好的代码可以自行替换掉

LPVOID WINAPI Memset(LPVOID dst, BYTE value, size_t size);
//自写Memset，避免使用标准库里的memset

WCHAR* WINAPI Wcsstr(CONST WCHAR* wcs1, CONST WCHAR* wcs2);
//自写Wcsstr，避免使用标准库里的wcsstr

LPVOID WINAPI Memcpy(LPVOID dst, CONST LPVOID src, size_t size);
//自写Memcpy，避免使用标准库里的memcpy

#endif
