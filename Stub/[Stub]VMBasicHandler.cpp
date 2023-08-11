#include <Windows.h>
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

#ifdef _WIN64
extern "C" {
	VOID WINAPI VMEntry();
	VOID WINAPI VMDispatcher();
	VOID WINAPI VMRetn();
	VOID WINAPI VMBegin();
	VOID WINAPI VMCheckESP();

	VOID WINAPI VMPushReg32();
	VOID WINAPI VMPushMem32();
	VOID WINAPI VMPushImm32();
	VOID WINAPI VMPopReg32();
	VOID WINAPI VMFree();
}
#else
VOID WINAPI VMEntry();
VOID WINAPI VMDispatcher();
VOID WINAPI VMRetn();
VOID WINAPI VMBegin();
VOID WINAPI VMCheckESP();

VOID WINAPI VMPushReg32();
VOID WINAPI VMPushMem32();
VOID WINAPI VMPushImm32();
VOID WINAPI VMPopReg32();
VOID WINAPI VMFree();
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMEntry() {
	_asm {
		push eax
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		pushfd

		mov edi, dword ptr[esp + 0x20] //edi指向字节码
		mov ebp, esp
		sub esp, 0x200
		mov esi, esp //此时esi是VMContext
		sub esp, 0x40

		jmp VMBegin
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMBegin() {
	_asm {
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

		add ebp, 4 //释放字节码
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMDispatcher() {
	_asm {
		movzx eax, byte ptr[edi]
		lea edi, dword ptr[edi + 1]

		//wait
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMCheckESP() {
	_asm {
		lea eax,dword ptr[esi + 0x100]
		cmp eax,ebp
		jl VMDispatcher
		mov edx,esi
		mov ecx,esp
		sub ecx,edx
		push edi
		mov edi,esp
		sub esp,0x60
		mov esi,esp
		push esi
		sub esp,0x40
		cld
		rep movsb
		pop esi
		pop edi
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMRetn() {
	_asm {
		xor eax, eax
		mov ax, word ptr[edi]
		add edi, 2
		mov ebx, dword ptr[ebp] //ebp存放着刚开始进入VMEntry的由Call压栈的返回地址，此时ebx就是返回地址
		add esp, 4 //释放空间（释放什么空间啊?）
		add esp, eax
		push ebx
		push ebp

		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push dword ptr[esi + VM_CONTEXT_EBP_OFFSET]
		push dword ptr[esi + VM_CONTEXT_EDI_OFFSET]
		push dword ptr[esi + VM_CONTEXT_ESI_OFFSET]
		push dword ptr[esi + VM_CONTEXT_EDX_OFFSET]
		push dword ptr[esi + VM_CONTEXT_ECX_OFFSET]
		push dword ptr[esi + VM_CONTEXT_EBX_OFFSET]
		push dword ptr[esi + VM_CONTEXT_EAX_OFFSET]
		pop eax
		pop ebx
		pop ecx
		pop edx
		pop esi
		pop edi
		pop ebp
		popfd
		pop esp
		retn
	}
}
#endif

//-----------

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushReg32(){
	_asm {
		xor eax, eax
		movzx eax, byte ptr[edi] //eax是VMContext中寄存器的偏移量
		add edi, 1
		mov eax, dword ptr[esi + eax]
		push eax
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushMem32(){
	_asm {
		xor edx,edx
		xor ecx,ecx
		mov eax, dword ptr[esp]
		test eax, eax
		cmovge edx, dword ptr[esi + eax]
		mov eax, dword ptr[esp + 4]
		test eax, eax
		cmovge ecx, dword ptr[esi + eax]
		imul ecx, dword ptr[esp + 8]
		add ecx, dword ptr[esp + 0x0C]
		add edx, ecx
		add esp, 0x10
		push edx
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushImm32(){
	_asm {
		mov eax, dword ptr[edi]
		add edi, 4
		push eax
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPopReg32(){
	_asm {
		xor eax, eax
		movzx eax, byte ptr[edi]
		add edi, 1
		pop dword ptr[esi + eax]
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMFree() {
	_asm {
		add esp, 4
		jmp VMCheckESP
	}
}
#endif