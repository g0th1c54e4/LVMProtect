#include <Windows.h>
#include "../StubInfo_Public.h"
#include "[Stub]APIInit.h"
#include "[Stub]basic_define.h"
#include "[Stub]main.h"
#include "[Stub]x32Hook.h"

#pragma comment(linker, "/merge:.data=.text")
#pragma comment(linker, "/merge:.rdata=.text")
#pragma comment(linker, "/section:.text,RWE")

#define SEH_EXCEPTION_STRUCTION_OFFSET 0x500
#define OLD_BYTECODE_SAVE_FSOFFSET 0x80 //此偏移来自TEB结构的User32Reserved成员

//异常处理中间代理
LONG CALLBACK VEH_ExceptionHandler_MiddleAgent(PEXCEPTION_POINTERS ExceptionInfo);
EXCEPTION_DISPOSITION __cdecl SEH_ExceptionHandler_MiddleAgent(PEXCEPTION_RECORD ExceptionRecord, LPVOID EstablisherFrame, PCONTEXT ContextRecord, LPVOID DispatcherContext);
VOID WINAPI ExceptionVMEnter();

x32hook conX32Hook;
PVOID CallBack_AddVectoredExceptionHandler(ULONG First, PVECTORED_EXCEPTION_HANDLER Handler);
PVOID VehMiddleAgent_ExceptionHandler = 0;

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
	_VirtualProtect = (VIRTUALPROTECT)_GetProcAddress((HANDLE)dwKernel32Base, ("VirtualProtect"));
}

#ifndef _WIN64
_declspec(naked)
VOID WINAPI StubEntry() {

	//APIInit();
	VMInit();
	//Call_Entry();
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
	VehMiddleAgent_ExceptionHandler = _AddVectoredExceptionHandler(TRUE, (PVECTORED_EXCEPTION_HANDLER)VEH_ExceptionHandler_MiddleAgent);
	_DisableThreadLibraryCalls(g_hCurrentModuleHandle);
	conX32Hook.InstallHook(_AddVectoredExceptionHandler, CallBack_AddVectoredExceptionHandler);
	//TODO：在此处随意编写你的壳代码-------------------------------
	
	_MessageBoxW(NULL, L"Welcome to LVMProtect.", L"LVMProtect:", MB_OK);
	
	//-----------------------------------------------------------
	return;
}

LONG CALLBACK VEH_ExceptionHandler_MiddleAgent(PEXCEPTION_POINTERS ExceptionInfo){
	//因为VEH和SEH接受到的异常信息虽然一致但不互通(即VEH无论怎么修改,SEH接受到的依旧是一个副本,不受影响)
	//所以VEH的异常信息修改仅针对于其他的VEH Handler
	if (((ExceptionInfo->ContextRecord->Eip >= share_info.dwVMEngineCodeAreaVA) && (ExceptionInfo->ContextRecord->Eip <= share_info.dwVMEngineCodeAreaVA + share_info.dwVMEngineCodeAreaSize)) &&
		((ExceptionInfo->ContextRecord->Edi >= share_info.dwVMOpcodeAreaVA) && (ExceptionInfo->ContextRecord->Edi <= share_info.dwVMOpcodeAreaVA + share_info.dwVMOpcodeAreaSize))) {
		
		DWORD dwVMOpCode = *(DWORD*)(ExceptionInfo->ContextRecord->Edi - 4);
		//BYTE bStackBackTrackBytes = *((BYTE*)&dwVMOpCode + 3);
		BYTE bVMEIPBackTrackBytes = *((BYTE*)&dwVMOpCode + 2);
		//保存原始字节码指针
		DWORD dwOldByteCode = ExceptionInfo->ContextRecord->Edi - 4 - bVMEIPBackTrackBytes;
		_asm {
			mov eax, dwOldByteCode
			mov dword ptr fs : [OLD_BYTECODE_SAVE_FSOFFSET] , eax
		 }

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

		ExceptionInfo->ContextRecord->Eip = (DWORD)ExceptionVMEnter;

		//构建在SEH链中能够第一个执行的SEH Handler
		DWORD dwLastSEHPointer = 0;
		DWORD dwCurrentESP = 0;
		_asm {
			mov eax, dword ptr fs : [0]
			mov dwLastSEHPointer, eax
			mov dwCurrentESP, esp
		}
		*(DWORD*)(dwCurrentESP - SEH_EXCEPTION_STRUCTION_OFFSET - 4) = (DWORD)SEH_ExceptionHandler_MiddleAgent;
		*(DWORD*)(dwCurrentESP - SEH_EXCEPTION_STRUCTION_OFFSET - 8) = dwLastSEHPointer;
		DWORD dwSEHStructionESP = dwCurrentESP - SEH_EXCEPTION_STRUCTION_OFFSET - 8;
		_asm {
			mov eax, dwSEHStructionESP
			mov dword ptr fs : [0] , eax
		}
	}

	return EXCEPTION_CONTINUE_SEARCH;
}

EXCEPTION_DISPOSITION __cdecl SEH_ExceptionHandler_MiddleAgent(PEXCEPTION_RECORD ExceptionRecord, LPVOID EstablisherFrame, PCONTEXT ContextRecord, LPVOID DispatcherContext) {
	if (((ContextRecord->Eip >= share_info.dwVMEngineCodeAreaVA) && (ContextRecord->Eip <= share_info.dwVMEngineCodeAreaVA + share_info.dwVMEngineCodeAreaSize)) &&
		((ContextRecord->Edi >= share_info.dwVMOpcodeAreaVA) && (ContextRecord->Edi <= share_info.dwVMOpcodeAreaVA + share_info.dwVMOpcodeAreaSize))) {
		
		DWORD dwVMOpCode = *(DWORD*)(ContextRecord->Edi - 4);
		//BYTE bStackBackTrackBytes = *((BYTE*)&dwVMOpCode + 3);
		BYTE bVMEIPBackTrackBytes = *((BYTE*)&dwVMOpCode + 2);
		//保存原始字节码指针
		DWORD dwOldByteCode = ContextRecord->Edi - 4 - bVMEIPBackTrackBytes;
		_asm {
			mov eax, dwOldByteCode
			mov dword ptr fs : [OLD_BYTECODE_SAVE_FSOFFSET] , eax
		}
		
		DWORD pVMCONTEXT = ContextRecord->Esi;
		ContextRecord->Eax = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EAX_OFFSET);
		ContextRecord->Ebx = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EBX_OFFSET);
		ContextRecord->Ecx = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_ECX_OFFSET);
		ContextRecord->Edx = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EDX_OFFSET);
		ContextRecord->Esp = ContextRecord->Ebp;
		ContextRecord->Ebp = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EBP_OFFSET);
		ContextRecord->Esi = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_ESI_OFFSET);
		ContextRecord->Edi = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EDI_OFFSET);
		ContextRecord->EFlags = *(DWORD*)(pVMCONTEXT + VM_CONTEXT_EFLAGS_OFFSET);

		ContextRecord->Eip = (DWORD)ExceptionVMEnter;
	}
	return ExceptionContinueSearch;
}

_declspec(naked)
VOID WINAPI ExceptionVMEnter() {
	_asm {
		//卸载SEH Handler
		push eax
		mov eax, dword ptr fs : [0]
		mov eax, dword ptr[eax]
		mov dword ptr fs : [0] , eax
		pop eax

		//进入VMEntry
		push dword ptr fs:[OLD_BYTECODE_SAVE_FSOFFSET]
		push VMEntry
		retn
	}
}

PVOID CallBack_AddVectoredExceptionHandler(ULONG First, PVECTORED_EXCEPTION_HANDLER Handler) {
	_RemoveVectoredExceptionHandler(VehMiddleAgent_ExceptionHandler);
	PVOID result = 0;
	if (!conX32Hook.SuspendHook()) { return 0; }

	result = _AddVectoredExceptionHandler(First, Handler);
	VehMiddleAgent_ExceptionHandler = _AddVectoredExceptionHandler(TRUE, (PVECTORED_EXCEPTION_HANDLER)VEH_ExceptionHandler_MiddleAgent);

	if (!conX32Hook.ResumeHook()) { return 0; }
	return result;
}