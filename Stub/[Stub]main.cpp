#include <Windows.h>
#include "../StubInfo_Public.h"
#include "[Stub]APIInit.h"
#include "[Stub]basic_define.h"
#include "[Stub]main.h"

#pragma comment(linker, "/merge:.data=.text")
#pragma comment(linker, "/merge:.rdata=.text")
#pragma comment(linker, "/section:.text,RWE")
LONG CALLBACK VEHExceptionLVMPCallBack1(PEXCEPTION_POINTERS ExceptionInfo);
VOID WINAPI ExceptionVMRet();
extern VOID WINAPI VMEntry();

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
	_AddVectoredExceptionHandler(1, (PVECTORED_EXCEPTION_HANDLER)VEHExceptionLVMPCallBack1);
	_DisableThreadLibraryCalls(g_hCurrentModuleHandle);
	//TODO：在此处随意编写你的壳代码-------------------------------
	
	_MessageBoxW(NULL, L"Welcome to LVMProtect.", L"LVMProtect:", MB_OK);
	
	//-----------------------------------------------------------
	return;
}

LONG CALLBACK VEHExceptionLVMPCallBack1(PEXCEPTION_POINTERS ExceptionInfo){
	if (((ExceptionInfo->ContextRecord->Eip >= share_info.dwVMEngineCodeAreaVA) && (ExceptionInfo->ContextRecord->Eip <= share_info.dwVMEngineCodeAreaVA + share_info.dwVMEngineCodeAreaSize)) &&
		((ExceptionInfo->ContextRecord->Edi >= share_info.dwVMOpcodeAreaVA) && (ExceptionInfo->ContextRecord->Edi <= share_info.dwVMOpcodeAreaVA + share_info.dwVMOpcodeAreaSize))) {
		//
		DWORD dwVMOpCode = *(DWORD*)(ExceptionInfo->ContextRecord->Edi - 4);
		//BYTE bStackBackTrackBytes = *((BYTE*)&dwVMOpCode + 3);
		BYTE bVMEIPBackTrackBytes = *((BYTE*)&dwVMOpCode + 2);
		// 要保存一下原始edi字节码指针
		BYTE* pbVMExceptionResotreArea = (BYTE*)share_info.dwExceptionResotreAreaVA;
		*(DWORD*)(pbVMExceptionResotreArea + 0) = ExceptionInfo->ContextRecord->Edi - 4 - bVMEIPBackTrackBytes;

		//
		DWORD pVMCONTEXT = ExceptionInfo->ContextRecord->Esi;
		ExceptionInfo->ContextRecord->Eax = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EAX_OFFSET);
		ExceptionInfo->ContextRecord->Ebx = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EBX_OFFSET);
		ExceptionInfo->ContextRecord->Ecx = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_ECX_OFFSET);
		ExceptionInfo->ContextRecord->Edx = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EDX_OFFSET);
		ExceptionInfo->ContextRecord->Esp = ExceptionInfo->ContextRecord->Ebp;
		ExceptionInfo->ContextRecord->Ebp = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EBP_OFFSET);
		ExceptionInfo->ContextRecord->Esi = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_ESI_OFFSET);
		ExceptionInfo->ContextRecord->Edi = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EDI_OFFSET);
		ExceptionInfo->ContextRecord->EFlags = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EFLAGS_OFFSET);

		ExceptionInfo->ContextRecord->Eip = (DWORD)ExceptionVMRet; //异常处理折返
	}
	return EXCEPTION_CONTINUE_SEARCH;
}

_declspec(naked)
VOID WINAPI ExceptionVMRet() {	
	// 堆栈要是变化了没有问题的，因为这也相当于增加的真实栈的可用空间
	_asm {
		push dword ptr[share_info.dwExceptionResotreAreaVA]
		push eax
		mov eax, dword ptr[share_info.dwExceptionResotreAreaVA]
		mov eax, dword ptr[eax]
		mov dword ptr[esp + 4], eax
		pop eax
		push VMEntry
		retn
	}
}