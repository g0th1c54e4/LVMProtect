#include <Windows.h>
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

extern DWORD JumpTable[255];
extern VOID WINAPI VMNormalHandlerInit();
extern VOID WINAPI VMDispatcher();
extern VOID WINAPI VMCheckESP();

//基本Handler使用VM作为前缀，普通Handler使用v作为前缀

#ifdef _WIN64
extern "C" {
	VOID WINAPI vAdd32();
	VOID WINAPI vAdd16();
	VOID WINAPI vAdd8();
	VOID WINAPI vSub32();
	VOID WINAPI vSub16();
	VOID WINAPI vSub8();
	VOID WINAPI vNop();
	VOID WINAPI vPushad();
	VOID WINAPI vPopad();
	VOID WINAPI vPushfd();
	VOID WINAPI vPopfd();

	VOID WINAPI vClc();
	VOID WINAPI vStc();
	VOID WINAPI vCmc();
	VOID WINAPI vCld();
	VOID WINAPI vStd();
	VOID WINAPI vCli();
	VOID WINAPI vSti();

	VOID WINAPI vCmp32();
	VOID WINAPI vCmp16();
	VOID WINAPI vCmp8();

	VOID WINAPI vTest32();
	VOID WINAPI vTest16();
	VOID WINAPI vTest8();

	VOID WINAPI vAnd32();
	VOID WINAPI vAnd16();
	VOID WINAPI vAnd8();

	VOID WINAPI vOr32();
	VOID WINAPI vOr16();
	VOID WINAPI vOr8();

	VOID WINAPI vXor32();
	VOID WINAPI vXor16();
	VOID WINAPI vXor8();
	/*
	VOID WINAPI vShl32();
	VOID WINAPI vShl16();
	VOID WINAPI vShl8();

	VOID WINAPI vShr32();
	VOID WINAPI vShr16();
	VOID WINAPI vShr8();
	*/
	VOID WINAPI vNor32();
	VOID WINAPI vNor16();
	VOID WINAPI vNor8();

	VOID WINAPI vLea();

	VOID WINAPI vPush16();
	VOID WINAPI vPush32();
	VOID WINAPI vPopMem32();
	VOID WINAPI vPopMem16();
	VOID WINAPI vPopReg32();
	VOID WINAPI vPopReg16();

	VOID WINAPI vLeave();

	VOID WINAPI vUnknown_Opcode();

}
#else
VOID WINAPI vAdd32();
VOID WINAPI vAdd16();
VOID WINAPI vAdd8();
VOID WINAPI vSub32();
VOID WINAPI vSub16();
VOID WINAPI vSub8();
VOID WINAPI vNop();
VOID WINAPI vPushad();
VOID WINAPI vPopad();
VOID WINAPI vPushfd();
VOID WINAPI vPopfd();

VOID WINAPI vClc();
VOID WINAPI vStc();
VOID WINAPI vCmc();
VOID WINAPI vCld();
VOID WINAPI vStd();
VOID WINAPI vCli();
VOID WINAPI vSti();

VOID WINAPI vCmp32();
VOID WINAPI vCmp16();
VOID WINAPI vCmp8();

VOID WINAPI vTest32();
VOID WINAPI vTest16();
VOID WINAPI vTest8();

VOID WINAPI vAnd32();
VOID WINAPI vAnd16();
VOID WINAPI vAnd8();

VOID WINAPI vOr32();
VOID WINAPI vOr16();
VOID WINAPI vOr8();

VOID WINAPI vXor32();
VOID WINAPI vXor16();
VOID WINAPI vXor8();
/*
VOID WINAPI vShl32();
VOID WINAPI vShl16();
VOID WINAPI vShl8();

VOID WINAPI vShr32();
VOID WINAPI vShr16();
VOID WINAPI vShr8();
*/
VOID WINAPI vNor32();
VOID WINAPI vNor16();
VOID WINAPI vNor8();

VOID WINAPI vPush32();
VOID WINAPI vPush16();
VOID WINAPI vPopMem32();
VOID WINAPI vPopMem16();
VOID WINAPI vPopReg32();
VOID WINAPI vPopReg16();

VOID WINAPI vLeave();

VOID WINAPI vUnknown_Opcode();

#endif

VOID WINAPI VMNormalHandlerInit() {
	JumpTable[VM_PUSHFD] = (DWORD)vPushfd;
	JumpTable[VM_PUSHAD] = (DWORD)vPushad;
	JumpTable[VM_POPFD] = (DWORD)vPopfd;
	JumpTable[VM_POPAD] = (DWORD)vPopad;

	JumpTable[VM_PUSH32] = (DWORD)vPush32;
	JumpTable[VM_PUSH16] = (DWORD)vPush16;
	JumpTable[VM_ADD32] = (DWORD)vAdd32;
	JumpTable[VM_ADD16] = (DWORD)vAdd16;
	JumpTable[VM_ADD8] = (DWORD)vAdd8;
	JumpTable[VM_SUB32] = (DWORD)vSub32;
	JumpTable[VM_SUB16] = (DWORD)vSub16;
	JumpTable[VM_SUB8] = (DWORD)vSub8;
	JumpTable[VM_POP_MEM32] = (DWORD)vPopMem32;
	JumpTable[VM_POP_MEM16] = (DWORD)vPopMem16;
	JumpTable[VM_POP_REG32] = (DWORD)vPopReg32;
	JumpTable[VM_POP_REG16] = (DWORD)vPopReg16;

	JumpTable[VM_NOP] = (DWORD)vNop;
	
	JumpTable[VM_CLC] = (DWORD)vClc;
	JumpTable[VM_STC] = (DWORD)vStc;
	JumpTable[VM_CMC] = (DWORD)vCmc;
	JumpTable[VM_CLD] = (DWORD)vCld;
	JumpTable[VM_STD] = (DWORD)vStd;
	JumpTable[VM_CLI] = (DWORD)vCli;
	JumpTable[VM_STI] = (DWORD)vSti;
	
	JumpTable[VM_NOR32] = (DWORD)vNor32;
	JumpTable[VM_NOR16] = (DWORD)vNor16;
	JumpTable[VM_NOR8] =  (DWORD)vNor8;

	JumpTable[VM_AND32] = (DWORD)vAnd32;
	JumpTable[VM_AND16] = (DWORD)vAnd16;
	JumpTable[VM_AND8] = (DWORD)vAnd8;

	JumpTable[VM_OR32] = (DWORD)vOr32;
	JumpTable[VM_OR16] = (DWORD)vOr16;
	JumpTable[VM_OR8] = (DWORD)vOr8;

	JumpTable[VM_XOR32] = (DWORD)vXor32;
	JumpTable[VM_XOR16] = (DWORD)vXor16;
	JumpTable[VM_XOR8] = (DWORD)vXor8;

	JumpTable[VM_TEST32] = (DWORD)vTest32;
	JumpTable[VM_TEST16] = (DWORD)vTest16;
	JumpTable[VM_TEST8] = (DWORD)vTest8;

	JumpTable[VM_CMP32] = (DWORD)vCmp32;
	JumpTable[VM_CMP16] = (DWORD)vCmp16;
	JumpTable[VM_CMP8] = (DWORD)vCmp8;
	/*
	JumpTable[VM_SHL32] = (DWORD)vShl32;
	JumpTable[VM_SHL16] = (DWORD)vShl16;
	JumpTable[VM_SHL8] = (DWORD)vShl8;

	JumpTable[VM_SHR32] = (DWORD)vShr32;
	JumpTable[VM_SHR16] = (DWORD)vShr16;
	JumpTable[VM_SHR8] = (DWORD)vShr8;
	*/
	JumpTable[VM_LEAVE] = (DWORD)vLeave;

	JumpTable[VM_UNKNOWN_OPCODE] = (DWORD)vUnknown_Opcode;

	return;
}

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAdd32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		add eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAdd16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		add ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAdd8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		add al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		sub esp, 1
		mov byte ptr[esp], al
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vSub32() {
	_asm {
		pop eax //被减数
		pop ebx //减数

		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		sub eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]

		push eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vSub16() {
	_asm {
		pop ax //被减数
		pop bx //减数

		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		sub ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]

		push ax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vSub8() {
	_asm {
		mov al, byte ptr[esp]//被减数
		add esp, 1
		mov bl, byte ptr[esp]//减数
		add esp, 1

		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		sub al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]

		sub esp, 1
		mov byte ptr[esp], al

		jmp VMDispatcher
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
		IsEsp:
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
		mov eax, dword ptr[esp + 0x10] //eax = BaseReg_offset
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg1
		test eax, eax
		cmovge edx, dword ptr[esi + eax] //此时edx = reg1
		jmp NEXT1
		IsEsp_reg1:
		test eax, eax
		cmovge edx, ebp
		jmp NEXT1

		NEXT1:
		mov eax, dword ptr[esp + 0xC] //eax = IndexReg_offset
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2:
		test eax, eax
		cmovge ecx, ebp //此时ecx = reg2
		jmp NEXT2

		NEXT2:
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
		mov dword ptr ds:[edx], eax
		jmp VMDispatcher

		FS_MODE:
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr fs:[edx], eax
		jmp VMDispatcher

		GS_MODE:
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr gs:[edx], eax
		jmp VMDispatcher

		SS_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr ss:[edx] , eax
		jmp VMDispatcher

		CS_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr cs:[edx] , eax
		jmp VMDispatcher

		ES_MODE :
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr es:[edx] , eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPopMem16() {
	_asm {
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
		mov word ptr ds:[edx], ax
		jmp VMDispatcher

		FS_MODE:
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr fs:[edx] , ax
		jmp VMDispatcher

		GS_MODE:
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr gs:[edx] , ax
		jmp VMDispatcher

		SS_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr ss:[edx] , ax
		jmp VMDispatcher

		CS_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr cs:[edx] , ax
		jmp VMDispatcher

		ES_MODE :
		mov ax, word ptr[ebp]
		add ebp, 2
		mov word ptr es:[edx] , ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vNop() {
	_asm {
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vClc () {
	_asm {
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		/*
		popfd
		clc
		pushfd
		*/
		and dword ptr[esp], 0xFFFFFFFE
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vStc() {
	_asm {
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		/*
		popfd
		stc
		pushfd
		*/
		or dword ptr[esp], 0x1
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCmc() {
	_asm {
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		/*
		popfd
		cmc
		pushfd
		*/
		xor dword ptr[esp], 0x1
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCld() {
	_asm {
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		/*
		popfd
		cld
		pushfd
		*/
		and dword ptr[esp], 0xFFFFFBFF
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vStd() {
	_asm {
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		/*
		popfd
		std
		pushfd
		*/
		or dword ptr[esp], 0x400
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCli() {
	_asm {
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cli
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vSti() {
	_asm {
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		sti
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vUnknown_Opcode() {
	_asm {
		nop
		pop eax //要跳转的地址

		sub ebp, 4
		mov dword ptr[ebp], eax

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

		ret
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vNor32() {
	_asm {
		pop eax
		pop ebx

		not eax
		not ebx
		and eax, ebx
		push eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vNor16() {
	_asm {
		pop ax
		pop bx

		not ax
		not bx
		and ax, bx
		push ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vNor8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1

		not al
		not bl
		and al, bl
		sub esp, 1
		mov byte ptr[esp], al
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAnd32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		and eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAnd16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		and ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAnd8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		and al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		sub esp, 1
		mov byte ptr[esp], al
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vOr32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		or eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vOr16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		or ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vOr8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		or al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		sub esp, 1
		mov byte ptr[esp], al
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vXor32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		xor eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vXor16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		xor ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vXor8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		xor al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		sub esp, 1
		mov byte ptr[esp], al
		jmp VMDispatcher
	}
}
#endif
/*
#ifndef _WIN64
_declspec(naked)
VOID WINAPI vShr32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		shr eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vShr16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		shr ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vShr8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		shr al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		sub esp, 1
		mov byte ptr[esp], al
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vShl32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		shl eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vShl16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		shl ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		push ax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vShl8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		shl al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		sub esp, 1
		mov byte ptr[esp], al
		jmp VMDispatcher
	}
}
#endif
*/

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCmp32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmp eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCmp16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmp ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCmp8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmp al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vTest32() {
	_asm {
		pop eax
		pop ebx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		test eax, ebx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vTest16() {
	_asm {
		pop ax
		pop bx
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		test ax, bx
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vTest8() {
	_asm {
		mov al, byte ptr[esp]
		add esp, 1
		mov bl, byte ptr[esp]
		add esp, 1
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		test al, bl
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		jmp VMDispatcher
	}
}
#endif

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
VOID WINAPI vLeave() {
	_asm {
		mov eax, dword ptr[esi + VM_CONTEXT_EBP_OFFSET]
		mov ebp, eax

		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[esi + VM_CONTEXT_EBP_OFFSET], eax
		jmp VMDispatcher
	}
}
#endif