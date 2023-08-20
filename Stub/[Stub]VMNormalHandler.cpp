#include <Windows.h>
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

extern DWORD JumpTable[255];
extern VOID WINAPI VMNormalHandlerInit();
extern VOID WINAPI VMDispatcher();

//基本Handler使用VM作为前缀，普通Handler使用v作为前缀

#ifdef _WIN64
extern "C" {
	VOID WINAPI vJmp();
	VOID WINAPI vJmpOffset();
	VOID WINAPI vAdd();
	VOID WINAPI vSub();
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

	VOID WINAPI vTest();
	VOID WINAPI vLea();
	VOID WINAPI vOr();
	VOID WINAPI vAnd();
	VOID WINAPI vShl();
	VOID WINAPI vShr();
	VOID WINAPI vCmp();
	VOID WINAPI vXor();
	VOID WINAPI vPush();
	VOID WINAPI vPopMem32();
	VOID WINAPI vPopReg32();
	VOID WINAPI vCall();
	VOID WINAPI vUnknown_Opcode();

	VOID WINAPI vJo();
	VOID WINAPI vJno();
	VOID WINAPI vJbe();
	VOID WINAPI vJs();
	VOID WINAPI vJns();
	VOID WINAPI vJp();
	VOID WINAPI vJnp();
	VOID WINAPI vJl();
	VOID WINAPI vJle();
	VOID WINAPI vJge();
	VOID WINAPI vJecxz();
}
#else
VOID WINAPI vJmp();
VOID WINAPI vJmpOffset();
VOID WINAPI vAdd();
VOID WINAPI vSub();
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

VOID WINAPI vTest();
VOID WINAPI vLea();
VOID WINAPI vOr();
VOID WINAPI vAnd();
VOID WINAPI vShl();
VOID WINAPI vShr();
VOID WINAPI vCmp();
VOID WINAPI vXor();
VOID WINAPI vPush();
VOID WINAPI vPopMem32();
VOID WINAPI vPopReg32();
VOID WINAPI vCall();

VOID WINAPI vJe();
VOID WINAPI vJne();
VOID WINAPI vJb();
VOID WINAPI vJae();
VOID WINAPI vJa();
VOID WINAPI vJg();
VOID WINAPI vJo();
VOID WINAPI vJno();
VOID WINAPI vJbe();
VOID WINAPI vJs();
VOID WINAPI vJns();
VOID WINAPI vJp();
VOID WINAPI vJnp();
VOID WINAPI vJl();
VOID WINAPI vJle();
VOID WINAPI vJge();
VOID WINAPI vJecxz();


VOID WINAPI vUnknown_Opcode();

#endif

VOID WINAPI VMNormalHandlerInit() {
	JumpTable[VM_JMP] = (DWORD)vJmp;
	JumpTable[VM_JMP_OFFSET] = (DWORD)vJmpOffset;
	JumpTable[VM_PUSH] = (DWORD)vPush;
	JumpTable[VM_ADD] = (DWORD)vAdd;
	JumpTable[VM_SUB] = (DWORD)vSub;
	JumpTable[VM_POP_MEM32] = (DWORD)vPopMem32;
	JumpTable[VM_POP_REG32] = (DWORD)vPopReg32;
	JumpTable[VM_CALL] = (DWORD)vCall;
	JumpTable[VM_NOP] = (DWORD)vNop;
	
	JumpTable[VM_CLC] = (DWORD)vClc;
	JumpTable[VM_STC] = (DWORD)vStc;
	JumpTable[VM_CMC] = (DWORD)vCmc;
	JumpTable[VM_CLD] = (DWORD)vCld;
	JumpTable[VM_STD] = (DWORD)vStd;
	JumpTable[VM_CLI] = (DWORD)vCli;
	JumpTable[VM_STI] = (DWORD)vSti;
	
	JumpTable[VM_JE] = (DWORD)vJe;
	JumpTable[VM_JNE] = (DWORD)vJne;
	JumpTable[VM_JB] = (DWORD)vJb;
	JumpTable[VM_JAE] = (DWORD)vJae;
	JumpTable[VM_JA] = (DWORD)vJa;
	JumpTable[VM_JG] = (DWORD)vJg;

	JumpTable[VM_JO] = (DWORD)vJo;
	JumpTable[VM_JNO] = (DWORD)vJno;
	JumpTable[VM_JBE] = (DWORD)vJbe;
	JumpTable[VM_JS] = (DWORD)vJs;
	JumpTable[VM_JNS] = (DWORD)vJns;
	JumpTable[VM_JP] = (DWORD)vJp;
	JumpTable[VM_JNP] = (DWORD)vJnp;
	JumpTable[VM_JL] = (DWORD)vJl;
	JumpTable[VM_JLE] = (DWORD)vJle;
	JumpTable[VM_JGE] = (DWORD)vJge;
	JumpTable[VM_JECXZ] = (DWORD)vJecxz;
	
	JumpTable[VM_UNKNOWN_OPCODE] = (DWORD)vUnknown_Opcode;


	return;
}


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJmp() {
	_asm {
		pop eax //此时eax是要跳转的地址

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
VOID WINAPI vJmpOffset() {
	_asm {
		pop eax //此时eax是要跳转的偏移地址
		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJe() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		
		cmove eax, dword ptr[esp]

		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4
		add edi, eax

		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJne() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovne eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJb() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovb eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJae() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovae eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJa() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmova eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJg() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovg eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJo() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovo eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJno() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovno eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJbe() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovbe eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJs() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovs eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJns() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovns eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJp() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovp eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJnp() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovnp eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJl() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovl eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJle() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovle eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJge() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovge eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJecxz() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovz eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		add edi, eax

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAdd() {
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
VOID WINAPI vSub() {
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
VOID WINAPI vPush() {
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
VOID WINAPI vPopReg32() { //如果失败就按照书上说的，全部参数换成DWORD型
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
VOID WINAPI vPopMem32() { //如果失败就按照书上说的，全部参数换成DWORD型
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
		xor eax, eax
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr[edx], eax
		jmp VMDispatcher
		FS_MODE:
		xor eax, eax
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr fs:[edx], eax
		jmp VMDispatcher
		GS_MODE:
		xor eax, eax
		mov eax, dword ptr[ebp]
		add ebp, 4
		mov dword ptr gs:[edx], eax
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCall() {
	_asm {
		nop
		pop eax
		pop ebx

		sub ebp, 8
		mov dword ptr[ebp], ebx
		mov dword ptr[ebp + 4], eax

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
		popfd
		clc
		pushfd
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
		popfd
		stc
		pushfd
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
		popfd
		cmc
		pushfd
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
		popfd
		cld
		pushfd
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
		popfd
		std
		pushfd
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