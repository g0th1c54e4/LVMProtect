#ifndef _LVMPROTECT_STUB_APIINIT
#define _LVMPROTECT_STUB_APIINIT

#include <Windows.h>

DWORD64 WINAPI GetKernelBase64();
DWORD WINAPI GetKernelBase32();
//获取Kernel基址，有更好的代码可以自行替换掉

DWORD WINAPI GetExportFunctionAddress32(LPVOID lpBuffer, LPCSTR lpFunctionName);
DWORD64 WINAPI GetExportFunctionAddress64(LPVOID lpBuffer, LPCSTR lpFunctionName);
//获取导出函数地址

//--------------------------------------------------------------------------
typedef LPVOID(WINAPI* GETPROCADDRESS)(HANDLE, LPCSTR);
typedef HANDLE(WINAPI* LOADLIBRARYA)(LPCSTR);
typedef int(WINAPI* MESSAGEBOXW)(HWND, LPCWSTR, LPCWSTR, UINT);
typedef HANDLE(WINAPI* CREATETHREAD)(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);
typedef BOOL(WINAPI* CLOSEHANDLE)(HANDLE);
typedef BOOL(WINAPI* DISABLETHREADLIBRARYCALLS)(HMODULE hLibModule);
typedef	INT(WINAPIV* WSPRINTFW)(LPWSTR lpOut, LPCWSTR lpIn, ...);
typedef	INT(WINAPIV* WSPRINTFA)(LPSTR lpOut, LPCSTR lpIn, ...);
typedef LPVOID(WINAPI* HEAPALLOC)(HANDLE, DWORD, SIZE_T);
typedef BOOL(WINAPI* HEAPFREE)(HANDLE, DWORD, LPVOID);
typedef HANDLE(WINAPI* GETPROCESSHEAP)();
typedef VOID(WINAPI* EXITPROCESS)(
	UINT uExitCode
	);
typedef DWORD(WINAPI* GETLASTERROR)();
typedef VOID(WINAPI* EXITTHREAD)(
	DWORD dwExitCode
	);
typedef BOOL(WINAPI* GETMODULEHANDLEEXW)(
	DWORD   dwFlags,
	LPCWSTR lpModuleName,
	HMODULE* phModule
	);
typedef PVOID (WINAPI* ADDVECTOREDEXCEPTIONHANDLER)(
	ULONG                       First,
	PVECTORED_EXCEPTION_HANDLER Handler
);
typedef ULONG (WINAPI * REMOVEVECTOREDEXCEPTIONHANDLER)(
	PVOID Handle
);
typedef BOOL (WINAPI* VIRTUALPROTECT)(
	LPVOID lpAddress,
	SIZE_T dwSize,
	DWORD  flNewProtect,
	PDWORD lpflOldProtect
);
//--------------------------------------------------------------------------
GETPROCADDRESS _GetProcAddress;
LOADLIBRARYA _LoadLibraryA;
MESSAGEBOXW _MessageBoxW;
CREATETHREAD _CreateThread;
CLOSEHANDLE _CloseHandle;
DISABLETHREADLIBRARYCALLS _DisableThreadLibraryCalls;
WSPRINTFW _wsprintfW;
WSPRINTFA _wsprintfA;
HEAPALLOC _HeapAlloc;
HEAPFREE _HeapFree;
GETPROCESSHEAP _GetProcessHeap;
EXITPROCESS _ExitProcess;
GETLASTERROR _GetLastError;
EXITTHREAD _ExitThread;
GETMODULEHANDLEEXW _GetModuleHandleExW;
ADDVECTOREDEXCEPTIONHANDLER _AddVectoredExceptionHandler;
REMOVEVECTOREDEXCEPTIONHANDLER _RemoveVectoredExceptionHandler;
VIRTUALPROTECT _VirtualProtect;
//--------------------------------------------------------------------------

#endif