#include <Windows.h>
#include "../StubInfo_Public.h"
#include "[Stub]APIInit.h"
#include "[Stub]basic_define.h"
#include "[Stub]main.h"

#pragma comment(linker, "/merge:.data=.text")
#pragma comment(linker, "/merge:.rdata=.text")
#pragma comment(linker, "/section:.text,RWE")
LONG CALLBACK VEHExceptionLVMPCallBack(PEXCEPTION_POINTERS ExceptionInfo);

VOID WINAPI APIInit() {
#ifdef _WIN64
	DWORD64 dwKernel32Base = GetKernelBase64();
	if (dwKernel32Base == NULL) { return; }
	_GetProcAddress = (GETPROCADDRESS)GetExportFunctionAddress64((LPVOID)dwKernel32Base, ("GetProcAddress"));
	if (_GetProcAddress == NULL) { return; }
	_LoadLibraryA = (LOADLIBRARYA)_GetProcAddress((HANDLE)dwKernel32Base, ("LoadLibraryA"));
	if (_LoadLibraryA == NULL) { return; }
	dwKernel32Base = (DWORD64)_LoadLibraryA(("kernel32.dll"));
	if (dwKernel32Base == NULL) { return; }
	DWORD64 dwUser32Base = (DWORD64)_LoadLibraryA(("user32.dll"));
#else
	DWORD dwKernel32Base = GetKernelBase32();
	if (dwKernel32Base == NULL) { return; }
	_GetProcAddress = (GETPROCADDRESS)GetExportFunctionAddress32((LPVOID)dwKernel32Base, ("GetProcAddress"));
	if (_GetProcAddress == NULL) { return; }
	_LoadLibraryA = (LOADLIBRARYA)_GetProcAddress((HANDLE)dwKernel32Base, ("LoadLibraryA"));
	if (_LoadLibraryA == NULL) { return; }
	dwKernel32Base = (DWORD)_LoadLibraryA(("kernel32.dll"));
	if (dwKernel32Base == NULL) { return; }
	DWORD dwUser32Base = (DWORD)_LoadLibraryA(("user32.dll"));
#endif
	if (dwUser32Base == 0) {
		return;
	}
	_MessageBoxW = (MESSAGEBOXW)_GetProcAddress((HANDLE)dwUser32Base, ("MessageBoxW"));
	_CreateThread = (CREATETHREAD)_GetProcAddress((HANDLE)dwKernel32Base, ("CreateThread"));
	_CloseHandle = (CLOSEHANDLE)_GetProcAddress((HANDLE)dwKernel32Base, ("CloseHandle"));
	_DisableThreadLibraryCalls = (DISABLETHREADLIBRARYCALLS)_GetProcAddress((HANDLE)dwKernel32Base, ("DisableThreadLibraryCalls"));
	_wsprintfW = (WSPRINTFW)_GetProcAddress((HANDLE)dwUser32Base, ("wsprintfW"));
	_HeapAlloc = (HEAPALLOC)_GetProcAddress((HANDLE)dwKernel32Base, ("HeapAlloc"));
	_GetProcessHeap = (GETPROCESSHEAP)_GetProcAddress((HANDLE)dwKernel32Base, ("GetProcessHeap"));
	_HeapFree = (HEAPFREE)_GetProcAddress((HANDLE)dwKernel32Base, ("HeapFree"));
	_ExitProcess = (EXITPROCESS)_GetProcAddress((HANDLE)dwKernel32Base, ("ExitProcess"));
	_wsprintfA = (WSPRINTFA)_GetProcAddress((HANDLE)dwUser32Base, ("wsprintfA"));
	_GetLastError = (GETLASTERROR)_GetProcAddress((HANDLE)dwKernel32Base, ("GetLastError"));
	_ExitThread = (EXITTHREAD)_GetProcAddress((HANDLE)dwKernel32Base, ("ExitThread"));
	_GetModuleHandleExW = (GETMODULEHANDLEEXW)_GetProcAddress((HANDLE)dwKernel32Base, ("GetModuleHandleExW"));
	_AddVectoredExceptionHandler = (ADDVECTOREDEXCEPTIONHANDLER)_GetProcAddress((HANDLE)dwKernel32Base, ("AddVectoredExceptionHandler"));
	_RemoveVectoredExceptionHandler = (REMOVEVECTOREDEXCEPTIONHANDLER)_GetProcAddress((HANDLE)dwKernel32Base, ("RemoveVectoredExceptionHandler"));
}

#ifndef _WIN64
_declspec(naked)
VOID WINAPI StubEntry() {

	APIInit();
	VMInit();
	Call_Entry();
	_asm {
		jmp share_info.OriginEntryPoint32
	}
}
#endif

VOID WINAPI Call_Entry() {
	if (!_GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCTSTR)APIInit, &g_hCurrentModuleHandle)) {
		//无法获取句柄
		return;
	}
	_AddVectoredExceptionHandler(1, (PVECTORED_EXCEPTION_HANDLER)VEHExceptionLVMPCallBack);
	_DisableThreadLibraryCalls(g_hCurrentModuleHandle);
	//TODO：在此处随意编写你的壳代码-------------------------------
	
	_MessageBoxW(NULL, L"Welcome to LVMProtect.", L"LVMProtect:", MB_OK);
	
	//-----------------------------------------------------------
	return;
}

LONG CALLBACK VEHExceptionLVMPCallBack(PEXCEPTION_POINTERS ExceptionInfo){
	
}