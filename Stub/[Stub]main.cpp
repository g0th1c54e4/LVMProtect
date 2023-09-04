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
	//_AddVectoredExceptionHandler(1, (PVECTORED_EXCEPTION_HANDLER)VEHExceptionLVMPCallBack1);
	_DisableThreadLibraryCalls(g_hCurrentModuleHandle);
	//TODO：在此处随意编写你的壳代码-------------------------------
	
	_MessageBoxW(NULL, L"Welcome to LVMProtect.", L"LVMProtect:", MB_OK);
	
	//-----------------------------------------------------------
	return;
}

LONG CALLBACK VEHExceptionLVMPCallBack1(PEXCEPTION_POINTERS ExceptionInfo){
	if (((ExceptionInfo->ContextRecord->Eip >= share_info.dwVMEngineCodeAreaVA) && (ExceptionInfo->ContextRecord->Eip <= share_info.dwVMEngineCodeAreaVA + share_info.dwVMEngineCodeAreaSize)) &&
		((ExceptionInfo->ContextRecord->Edi >= share_info.dwVMOpcodeAreaVA) && (ExceptionInfo->ContextRecord->Edi <= share_info.dwVMOpcodeAreaVA + share_info.dwVMOpcodeAreaSize))) {
		// 这里要做大修改
		BYTE* pbVMExceptionResotreArea = (BYTE*)share_info.dwExceptionResotreAreaVA;

		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_EAX_OFFSET) = ExceptionInfo->ContextRecord->Eax;
		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_ECX_OFFSET) = ExceptionInfo->ContextRecord->Ecx;
		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_EDX_OFFSET) = ExceptionInfo->ContextRecord->Edx;
		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_EBX_OFFSET) = ExceptionInfo->ContextRecord->Ebx;
		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_EBP_OFFSET) = 0x00000000;//ExceptionInfo->ContextRecord->Ebp;
		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_ESI_OFFSET) = 0x00000000;//ExceptionInfo->ContextRecord->Esi;
		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_EDI_OFFSET) = ExceptionInfo->ContextRecord->Edi;
		*(DWORD*)(pbVMExceptionResotreArea + VM_CONTEXT_EFLAGS_OFFSET) = ExceptionInfo->ContextRecord->EFlags;
		pbVMExceptionResotreArea += VM_CONTEXT_SIZE;

		*(DWORD*)(pbVMExceptionResotreArea) = ExceptionInfo->ContextRecord->Eip;
		pbVMExceptionResotreArea += sizeof(DWORD);

		DWORD dwVMStackSize = ExceptionInfo->ContextRecord->Esi - ExceptionInfo->ContextRecord->Esp;
		*(DWORD*)pbVMExceptionResotreArea = dwVMStackSize;
		pbVMExceptionResotreArea += sizeof(DWORD);

		Memcpy((LPVOID)pbVMExceptionResotreArea, (LPVOID)ExceptionInfo->ContextRecord->Esp, dwVMStackSize);//从低地址到高地址复制
		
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
	// 不会有push 字节码
	// 堆栈要是变化了没有问题的，因为这也相当于增加的真实栈的可用空间
	// 假设esp和ebp可能有变化
	_asm {
		push eax
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		pushfd

		//这里自己设置edi  (从这里开始,eax,ebx,ecx,edx四个寄存器都为闲置状态,其他寄存器写完值后不允许再进行操作)
		mov eax, dword ptr[share_info.dwExceptionResotreAreaVA]
		mov edi, dword ptr[eax + VM_CONTEXT_EDI_OFFSET]

		mov ebp, esp
		sub esp, 0x200

		mov esi, esp
		sub esp, 0x40
		//这里自己写回八大寄存器和Eflags
		mov eax, dword ptr[ebp] //EFlags
		mov dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //ebp
		mov dword ptr[esi + VM_CONTEXT_EBP_OFFSET], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //edi
		mov dword ptr[esi + VM_CONTEXT_EDI_OFFSET], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //esi
		mov dword ptr[esi + VM_CONTEXT_ESI_OFFSET], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //edx
		mov dword ptr[esi + VM_CONTEXT_EDX_OFFSET], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //ecx
		mov dword ptr[esi + VM_CONTEXT_ECX_OFFSET], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //ebx
		mov dword ptr[esi + VM_CONTEXT_EBX_OFFSET], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //eax
		mov dword ptr[esi + VM_CONTEXT_EAX_OFFSET], eax
		add ebp, 4
		//写回vm栈数据
		mov eax, dword ptr[share_info.dwExceptionResotreAreaVA]
		push edi //暂时保存edi
		push esi //暂时保存esi
		lea esi, dword ptr[eax + VM_CONTEXT_SIZE + 0x08] //此时ebx指向vm栈数据
		mov ecx, dword ptr[eax + VM_CONTEXT_SIZE + 0x04] //此时eax是vm栈大小
		lea edi, dword ptr[esp + 0x08]//这里要加0x08是因为前面刚刚push进来的edi和esi

		cld //向高地址增加
		rep movsb
		pop esi
		pop edi

		//修复eax,ebx,ecx,edx,eflags
		push dword ptr[eax + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		mov edx, dword ptr[eax + VM_CONTEXT_EDX_OFFSET]
		mov ecx, dword ptr[eax + VM_CONTEXT_ECX_OFFSET]
		mov ebx, dword ptr[eax + VM_CONTEXT_EBX_OFFSET]
		push dword ptr[eax + VM_CONTEXT_SIZE]
		mov eax, dword ptr[eax + VM_CONTEXT_EAX_OFFSET]
		
		//跳转
		retn
	}
}