#include <Windows.h>
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

extern DWORD JumpTable[0xFFFF];
extern VOID WINAPI VMStackHandlerInit();
extern VOID WINAPI VMDispatcher();
extern VOID WINAPI VMCheckESP();

//基本Handler使用VM作为前缀，普通Handler使用v作为前缀

#ifdef _WIN64
extern "C" {
	VOID WINAPI vPushad();
	VOID WINAPI vPopad();
	VOID WINAPI vPushfd();
	VOID WINAPI vPopfd();

	VOID WINAPI vPush32();
	VOID WINAPI vPush16();
	VOID WINAPI vPopMem32();
	VOID WINAPI vPopMem16();
	VOID WINAPI vPopReg32();
	VOID WINAPI vPopReg16();
}
#else
VOID WINAPI vPushad();
VOID WINAPI vPopad();
VOID WINAPI vPushfd();
VOID WINAPI vPopfd();

VOID WINAPI vPush32();
VOID WINAPI vPush16();
VOID WINAPI vPopMem32();
VOID WINAPI vPopMem16();
VOID WINAPI vPopReg32();
VOID WINAPI vPopReg16();

#endif

VOID WINAPI VMStackHandlerInit() {
	JumpTable[VM_POP_MEM32] = (DWORD)vPopMem32;
	JumpTable[VM_POP_MEM16] = (DWORD)vPopMem16;
	JumpTable[VM_POP_REG32] = (DWORD)vPopReg32;
	JumpTable[VM_POP_REG16] = (DWORD)vPopReg16;

	JumpTable[VM_PUSHFD] = (DWORD)vPushfd;
	JumpTable[VM_PUSHAD] = (DWORD)vPushad;
	JumpTable[VM_POPFD] = (DWORD)vPopfd;
	JumpTable[VM_POPAD] = (DWORD)vPopad;

	JumpTable[VM_PUSH32] = (DWORD)vPush32;
	JumpTable[VM_PUSH16] = (DWORD)vPush16;
}


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPushfd() {
	_asm {
		mov eax, dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], eax

		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPushad() {
	_asm {
		mov eax, ebp

		mov ebx, dword ptr[esi + VM_CONTEXT_EAX_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], ebx

		mov ebx, dword ptr[esi + VM_CONTEXT_ECX_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], ebx

		mov ebx, dword ptr[esi + VM_CONTEXT_EDX_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], ebx

		mov ebx, dword ptr[esi + VM_CONTEXT_EBX_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], ebx

		mov ebx, eax
		sub ebp, 4
		mov dword ptr[ebp], ebx

		mov ebx, dword ptr[esi + VM_CONTEXT_EBP_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], ebx

		mov ebx, dword ptr[esi + VM_CONTEXT_ESI_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], ebx

		mov ebx, dword ptr[esi + VM_CONTEXT_EDI_OFFSET]
		sub ebp, 4
		mov dword ptr[ebp], ebx

		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPopfd() {
	_asm {
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET], eax

		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPopad() {
	_asm {
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_EDI_OFFSET], eax

		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_ESI_OFFSET], eax

		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_EBP_OFFSET], eax

		add ebp, 4

		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_EBX_OFFSET], eax

		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_EDX_OFFSET], eax

		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_ECX_OFFSET], eax

		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_EAX_OFFSET], eax

		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPush32() {
	_asm {
		pop eax

		sub ebp, 4
		mov dword ptr[ebp], eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPush16() {
	_asm {
		pop ax

		sub ebp, 2
		mov word ptr[ebp], ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPopReg32() {
	_asm {
		mov eax, dword ptr[ebp] //此时eax就是从真实栈获取的数据
		add ebp, 4

		pop ebx //此时ebx是reg_offset
		cmp ebx, VM_CONTEXT_ESP
		je IsEsp
		mov dword ptr[esi + ebx], eax
		jmp VMDispatcher
		IsEsp :
		mov ebp, eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPopReg16() {
	_asm {
		mov ax, word ptr[ebp] //此时ax就是从真实栈获取的数据
		add ebp, 2

		pop ebx //此时ebx是reg_offset
		cmp ebx, VM_CONTEXT_ESP
		je IsEsp
		mov word ptr[esi + ebx], ax
		jmp VMDispatcher
		IsEsp :
		mov bp, ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPopMem32() {
	_asm {
		xor edx, edx
		xor ecx, ecx

		mov eax, dword ptr[esp + 0x10] //eax = BaseReg_offset
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg1
		test eax, eax
		cmovge edx, dword ptr[esi + eax] //此时edx = reg1
		jmp NEXT1
		IsEsp_reg1 :
		test eax, eax
		cmovge edx, ebp
		jmp NEXT1

		NEXT1 :
		mov eax, dword ptr[esp + 0xC] //eax = IndexReg_offset
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2 :
		test eax, eax
		cmovge ecx, ebp //此时ecx = reg2
		jmp NEXT2

		NEXT2 :
		mov eax, dword ptr[esp + 0x8] //eax = Scale
		imul ecx, eax //此时ecx = reg2 * Scale
		add ecx, dword ptr[esp + 0x4] //此时ecx = reg2 * Scale + Displacement

		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1

		mov eax, dword ptr[esp]
		add esp, 0x10
		cmp eax, FSSecReg
		je FS_MODE
		cmp eax, GSSecReg
		je GS_MODE
		cmp eax, SSSecReg
		je SS_MODE
		cmp eax, CSSecReg
		je CS_MODE
		cmp eax, ESSecReg
		je ES_MODE
		//DS_MODE:
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr ds : [edx] , eax
		jmp VMDispatcher

		FS_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr fs : [edx] , eax
		jmp VMDispatcher

		GS_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr gs : [edx] , eax
		jmp VMDispatcher

		SS_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr ss : [edx] , eax
		jmp VMDispatcher

		CS_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr cs : [edx] , eax
		jmp VMDispatcher

		ES_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr es : [edx] , eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPopMem16() {
	_asm {
		xor edx, edx
		xor ecx, ecx

		mov eax, dword ptr[esp + 0x10] //eax = BaseReg_offset
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg1
		test eax, eax
		cmovge edx, dword ptr[esi + eax] //此时edx = reg1
		jmp NEXT1
		IsEsp_reg1 :
		test eax, eax
		cmovge edx, ebp
		jmp NEXT1

		NEXT1 :
		mov eax, dword ptr[esp + 0xC] //eax = IndexReg_offset
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2 :
		test eax, eax
		cmovge ecx, ebp //此时ecx = reg2
		jmp NEXT2

		NEXT2 :
		mov eax, dword ptr[esp + 0x8] //eax = Scale
		imul ecx, eax //此时ecx = reg2 * Scale
		add ecx, dword ptr[esp + 0x4] //此时ecx = reg2 * Scale + Displacement

		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1

		mov eax, dword ptr[esp]
		add esp, 0x10
		cmp eax, FSSecReg
		je FS_MODE
		cmp eax, GSSecReg
		je GS_MODE
		cmp eax, SSSecReg
		je SS_MODE
		cmp eax, CSSecReg
		je CS_MODE
		cmp eax, ESSecReg
		je ES_MODE

		//DS_MODE:
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr ds : [edx] , ax
		jmp VMDispatcher

		FS_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr fs : [edx] , ax
		jmp VMDispatcher

		GS_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr gs : [edx] , ax
		jmp VMDispatcher

		SS_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr ss : [edx] , ax
		jmp VMDispatcher

		CS_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr cs : [edx] , ax
		jmp VMDispatcher

		ES_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr es : [edx] , ax
		jmp VMDispatcher
	}
}
#endif