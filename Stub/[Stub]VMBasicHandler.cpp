#include <Windows.h>
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

//基本Handler使用VM作为前缀，普通Handler使用v作为前缀

extern DWORD JumpTable[0xFFFF];
extern VOID WINAPI VMBasicHandlerInit();

#ifdef _WIN64
extern "C" {
	VOID WINAPI VMEntry();
	VOID WINAPI VMDispatcher();
	VOID WINAPI VMBegin();
	VOID WINAPI VMCheckESP();
	VOID WINAPI VMFree();
	VOID WINAPI VMRetn();


	VOID WINAPI VMPushReg32();
	VOID WINAPI VMPushReg16();
	VOID WINAPI VMPushReg8H();
	VOID WINAPI VMPushReg8L();

	VOID WINAPI VMPushMem32();
	VOID WINAPI VMPushMem16();
	VOID WINAPI VMPushMem8();

	VOID WINAPI VMPushImm32();
	VOID WINAPI VMPushImm16();
	VOID WINAPI VMPushImm8();

	VOID WINAPI VMPopReg32();
	VOID WINAPI VMPopReg16();
	VOID WINAPI VMPopReg8H();
	VOID WINAPI VMPopReg8L();

	VOID WINAPI VMPopMem32();
	VOID WINAPI VMPopMem16();
	VOID WINAPI VMPopMem8();
	
	VOID WINAPI VMSaveEsp();
	VOID WINAPI VMRestoreEsp();

}
#else

VOID WINAPI VMEntry();
VOID WINAPI VMDispatcher();
VOID WINAPI VMBegin();
VOID WINAPI VMCheckESP();
VOID WINAPI VMFree();
VOID WINAPI VMRetn();

VOID WINAPI VMPushReg32();
VOID WINAPI VMPushReg16();
VOID WINAPI VMPushReg8H();
VOID WINAPI VMPushReg8L();

VOID WINAPI VMPushMem32();
VOID WINAPI VMPushMem16();
VOID WINAPI VMPushMem8();

VOID WINAPI VMPushImm32();
VOID WINAPI VMPushImm16();
VOID WINAPI VMPushImm8();

VOID WINAPI VMPopReg32();
VOID WINAPI VMPopReg16();
VOID WINAPI VMPopReg8H();
VOID WINAPI VMPopReg8L();

VOID WINAPI VMPopMem32();
VOID WINAPI VMPopMem16();
VOID WINAPI VMPopMem8();

VOID WINAPI VMSaveEsp();
VOID WINAPI VMRestoreEsp();
#endif

//基本Handler初始化
VOID WINAPI VMBasicHandlerInit() {
	JumpTable[VMD_PUSH_IMM32] = (DWORD)VMPushImm32;
	JumpTable[VMD_PUSH_IMM16] = (DWORD)VMPushImm16;
	JumpTable[VMD_PUSH_IMM8] = (DWORD)VMPushImm8;

	JumpTable[VMD_PUSH_REG32] = (DWORD)VMPushReg32;
	JumpTable[VMD_PUSH_REG16] = (DWORD)VMPushReg16;
	JumpTable[VMD_PUSH_REG8H] = (DWORD)VMPushReg8H;
	JumpTable[VMD_PUSH_REG8L] = (DWORD)VMPushReg8L;

	JumpTable[VMD_PUSH_MEM32] = (DWORD)VMPushMem32;
	JumpTable[VMD_PUSH_MEM16] = (DWORD)VMPushMem16;
	JumpTable[VMD_PUSH_MEM8] = (DWORD)VMPushMem8;

	JumpTable[VMD_POP_REG32] = (DWORD)VMPopReg32;
	JumpTable[VMD_POP_REG16] = (DWORD)VMPopReg16;
	JumpTable[VMD_POP_REG8H] = (DWORD)VMPopReg8H;
	JumpTable[VMD_POP_REG8L] = (DWORD)VMPopReg8L;

	JumpTable[VMD_POP_MEM32] = (DWORD)VMPopMem32;
	JumpTable[VMD_POP_MEM16] = (DWORD)VMPopMem16;
	JumpTable[VMD_POP_MEM8] = (DWORD)VMPopMem8;


	JumpTable[VMD_FREE] = (DWORD)VMFree;
	JumpTable[VMD_RETN] = (DWORD)VMRetn;

	JumpTable[VMD_SAVEESP] = (DWORD)VMSaveEsp;
	JumpTable[VMD_RESTOREESP] = (DWORD)VMRestoreEsp;
	return;
}

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMEntry() {
	//push 字节码
	_asm {
		push eax
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		pushfd

		mov edi, dword ptr[esp + 0x20] //edi指向字节码(edi ==> vm_eip)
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
		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMDispatcher() {
	_asm {
		xor eax, eax
		movzx eax, word ptr[edi]
		lea edi, dword ptr[edi + 4]

		jmp dword ptr[eax * 4 + JumpTable]
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMCheckESP() {
	_asm {
		lea eax, dword ptr[esi + 0x100]
		cmp eax, ebp
		jl VMDispatcher

		lea ecx, dword ptr[esi + VM_CONTEXT_SIZE]
		sub ecx, esp  //此时ecx是要复制的大小(VM栈顶部到VM_CONTEXT的尾部)

		mov eax, edi   //原始edi是虚拟字节码，需要保存。这里使用eax保存原始edi
		neg ecx
		lea edi, dword ptr[esp + ecx]
		neg ecx

		mov ebx, edi//保存新esp

		mov esi, esp

		cld	//使用CLD指令向下复制
		rep movsb
		
		lea esi, dword ptr[esp - VM_CONTEXT_SIZE] //修正esi
		mov esp, ebx //修正esp
		mov edi, eax //修正edi
		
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
		//add edi, 2           //应该可以不需要的
		mov ebx, dword ptr[ebp]

		mov dword ptr[ebp + eax], ebx
		add ebp, eax

		push ebp //压入原始栈指针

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

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMFree() {
	_asm {
		add esp, 4
		jmp VMCheckESP
	}
}
#endif

//-----------

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushReg32(){
	_asm {
		xor eax, eax //清除eax
		movzx eax, byte ptr[edi] //eax是VMContext中寄存器的偏移量
		cmp eax, VM_CONTEXT_ESP
		je IsEsp

		mov eax, dword ptr[esi + eax]
		push eax
		add edi, 1 //vm_eip += 1
		jmp VMCheckESP

		IsEsp:

		mov eax, ebp
		push eax
		add edi, 1 //vm_eip += 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushReg16() {
	_asm {
		xor eax, eax //清除eax
		movzx eax, byte ptr[edi] //eax是VMContext中寄存器的偏移量
		cmp eax, VM_CONTEXT_ESP
		je IsEsp

		mov eax, dword ptr[esi + eax]
		push ax
		add edi, 1 //vm_eip += 1
		jmp VMCheckESP

		IsEsp :

		mov eax, ebp
		push ax
		add edi, 1 //vm_eip += 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushReg8H() {
	_asm {
		xor eax, eax //清除eax
		movzx eax, byte ptr[edi] //eax是VMContext中寄存器的偏移量

		mov eax, dword ptr[esi + eax]

		sub esp, 1
		mov byte ptr[esp], ah
		add edi, 1 //vm_eip += 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushReg8L() {
	_asm {
		xor eax, eax //清除eax
		movzx eax, byte ptr[edi] //eax是VMContext中寄存器的偏移量

		mov eax, dword ptr[esi + eax]

		sub esp, 1

		mov byte ptr[esp], al
		add edi, 1 //vm_eip += 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushMem32(){
	_asm {
		xor edx, edx
		xor ecx, ecx

		xor eax, eax
		mov eax, dword ptr[edi]
		//add edi, 4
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
		xor eax, eax
		mov eax, dword ptr[edi + 4]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2:
		test eax, eax
		cmovge ecx, ebp
		jmp NEXT2

		NEXT2:
		imul ecx, dword ptr[edi + 8] //此时ecx = reg2 * Scale
		//add edi, 4

		add ecx, dword ptr[edi + 12] //此时ecx = reg2 * Scale + Displacement
		//add edi, 4
		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1
		//注意:edx此时还是地址，不是地址中的数据

		xor eax, eax
		movzx eax, byte ptr[edi + 16]
		//add edi, 1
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
		push dword ptr ds:[edx]
		add edi, 17
		jmp VMCheckESP

		FS_MODE:
		push dword ptr fs:[edx]
		add edi, 17
		jmp VMCheckESP

		GS_MODE:
		push dword ptr gs:[edx]
		add edi, 17
		jmp VMCheckESP

		SS_MODE:
		push dword ptr ss:[edx]
		add edi, 17
		jmp VMCheckESP

		CS_MODE :
		push dword ptr cs:[edx]
		add edi, 17
		jmp VMCheckESP

		ES_MODE :
		push dword ptr es:[edx]
		add edi, 17
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushMem16() {
	_asm {
		xor edx, edx
		xor ecx, ecx

		xor eax, eax
		mov eax, dword ptr[edi]
		//add edi, 4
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
		xor eax, eax
		mov eax, dword ptr[edi + 4]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2 :
		test eax, eax
		cmovge ecx, ebp
		jmp NEXT2

		NEXT2 :
		imul ecx, dword ptr[edi + 8] //此时ecx = reg2 * Scale
		//add edi, 4

		add ecx, dword ptr[edi + 12] //此时ecx = reg2 * Scale + Displacement
		//add edi, 4
		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1
		//注意:edx此时还是地址，不是地址中的数据

		xor eax, eax
		movzx eax, byte ptr[edi + 16]
		//add edi, 1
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
		push word ptr ds:[edx]
		add edi, 17
		jmp VMCheckESP

		FS_MODE :
		push word ptr fs:[edx]
		add edi, 17
		jmp VMCheckESP

		GS_MODE :
		push word ptr gs:[edx]
		add edi, 17
		jmp VMCheckESP

		SS_MODE :
		push word ptr ss:[edx]
		add edi, 17
		jmp VMCheckESP

		CS_MODE :
		push word ptr cs:[edx]
		add edi, 17
		jmp VMCheckESP

		ES_MODE :
		push word ptr es:[edx]
		add edi, 17
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushMem8() {
	_asm {
		xor edx, edx
		xor ecx, ecx

		xor eax, eax
		mov eax, dword ptr[edi]
		//add edi, 4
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
		xor eax, eax
		mov eax, dword ptr[edi + 4]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2 :
		test eax, eax
		cmovge ecx, ebp
		jmp NEXT2

		NEXT2 :
		imul ecx, dword ptr[edi + 8] //此时ecx = reg2 * Scale
		//add edi, 4

		add ecx, dword ptr[edi + 12] //此时ecx = reg2 * Scale + Displacement
		//add edi, 4
		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1
		//注意:edx此时还是地址，不是地址中的数据

		xor eax, eax
		movzx eax, byte ptr[edi + 16]
		//add edi, 1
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
		sub esp, 1
		mov al, byte ptr ds:[edx]
		mov byte ptr[esp], al
		add edi, 17
		jmp VMCheckESP

		FS_MODE :
		sub esp, 1
		mov al, byte ptr fs:[edx]
		mov byte ptr[esp], al
		add edi, 17
		jmp VMCheckESP

		GS_MODE :
		sub esp, 1
		mov al, byte ptr gs:[edx]
		mov byte ptr[esp], al
		add edi, 17
		jmp VMCheckESP

		SS_MODE :
		sub esp, 1
		mov al, byte ptr ss:[edx]
		mov byte ptr[esp], al
		add edi, 17
		jmp VMCheckESP

		CS_MODE :
		sub esp, 1
		mov al, byte ptr cs:[edx]
		mov byte ptr[esp], al
		add edi, 17
		jmp VMCheckESP

		ES_MODE :
		sub esp, 1
		mov al, byte ptr es:[edx]
		mov byte ptr[esp], al
		add edi, 17
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushImm32(){
	_asm {
		mov eax, dword ptr[edi]
		push eax
		add edi, 4
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushImm16() {
	_asm {
		mov eax, dword ptr[edi]
		push ax
		add edi, 4
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPushImm8() {
	_asm {
		mov eax, dword ptr[edi]
		sub esp, 1
		mov byte ptr[esp], al
		add edi, 4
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
		cmp eax, VM_CONTEXT_ESP
		je IsEsp
		pop dword ptr[esi + eax]
		add edi, 1
		jmp VMCheckESP
		IsEsp:
		pop ebp
		add edi, 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPopReg16() {
	_asm {
		xor eax, eax
		movzx eax, byte ptr[edi]
		cmp eax, VM_CONTEXT_ESP
		je IsEsp

		mov bx, word ptr[esp]
		add esp, 2
		mov word ptr[esi + eax],bx
		add edi, 1
		jmp VMCheckESP

		IsEsp :

		mov bx, word ptr[esp]
		add esp, 2
		mov bp, bx
		add edi, 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPopReg8H() {
	_asm {
		xor eax, eax
		movzx eax, byte ptr[edi]
		
		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr[esi + eax + 1], bl
		add edi, 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPopReg8L() {
	_asm {
		xor eax, eax
		movzx eax, byte ptr[edi]

		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr[esi + eax], bl
		add edi, 1
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPopMem32() {
	_asm {
		xor edx, edx
		xor ecx, ecx

		xor eax, eax
		mov eax, dword ptr[edi]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg1
		test eax, eax
		cmovge edx, dword ptr[esi + eax] //此时edx是reg1
		jmp NEXT1
		IsEsp_reg1:
		test eax, eax
		cmovge edx, ebp
		jmp NEXT1

		NEXT1:
		xor eax, eax
		mov eax, dword ptr[edi + 4]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2:
		test eax, eax
		cmovge ecx, ebp
		jmp NEXT2

		NEXT2:
		imul ecx, dword ptr[edi + 8] //此时ecx = reg2 * Scale
		//add edi, 4

		add ecx, dword ptr[edi + 12] //此时ecx = reg2 * Scale + Displacement
		//add edi, 4
		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1

		xor eax, eax
		movzx eax, byte ptr[edi + 16]
		//add edi, 1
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
		pop dword ptr ds:[edx]
		add edi, 17
		jmp VMCheckESP

		FS_MODE:
		pop dword ptr fs:[edx]
		add edi, 17
		jmp VMCheckESP

		GS_MODE:
		pop dword ptr gs:[edx]
		add edi, 17
		jmp VMCheckESP

		SS_MODE :
		pop dword ptr ss:[edx]
		add edi, 17
		jmp VMCheckESP

		CS_MODE :
		pop dword ptr cs:[edx]
		add edi, 17
		jmp VMCheckESP

		ES_MODE :
		pop dword ptr es:[edx]
		add edi, 17
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPopMem16() {
	_asm {
		xor edx, edx
		xor ecx, ecx

		xor eax, eax
		mov eax, dword ptr[edi]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg1
		test eax, eax
		cmovge edx, dword ptr[esi + eax] //此时edx是reg1
		jmp NEXT1
		IsEsp_reg1 :
		test eax, eax
		cmovge edx, ebp
		jmp NEXT1

		NEXT1 :
		xor eax, eax
		mov eax, dword ptr[edi + 4]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2 :
		test eax, eax
		cmovge ecx, ebp
		jmp NEXT2

		NEXT2 :
		imul ecx, dword ptr[edi + 8] //此时ecx = reg2 * Scale
		//add edi, 4

		add ecx, dword ptr[edi + 12] //此时ecx = reg2 * Scale + Displacement
		//add edi, 4
		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1

		xor eax, eax
		movzx eax, byte ptr[edi + 16]
		//add edi, 1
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
		mov bx, word ptr[esp]
		add esp, 2
		mov word ptr ds:[edx], bx
		add edi, 17
		jmp VMCheckESP

		FS_MODE :
		mov bx, word ptr[esp]
		add esp, 2
		mov word ptr fs:[edx], bx
		add edi, 17
		jmp VMCheckESP

		GS_MODE :
		mov bx, word ptr[esp]
		add esp, 2
		mov word ptr gs:[edx], bx
		add edi, 17
		jmp VMCheckESP

		SS_MODE :
		mov bx, word ptr[esp]
		add esp, 2
		mov word ptr ss:[edx] , bx
		add edi, 17
		jmp VMCheckESP

		CS_MODE :
		mov bx, word ptr[esp]
		add esp, 2
		mov word ptr cs:[edx] , bx
		add edi, 17
		jmp VMCheckESP

		ES_MODE :
		mov bx, word ptr[esp]
		add esp, 2
		mov word ptr es:[edx] , bx
		add edi, 17
		jmp VMCheckESP
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMPopMem8() {
	_asm {
		xor edx, edx
		xor ecx, ecx

		xor eax, eax
		mov eax, dword ptr[edi]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg1
		test eax, eax
		cmovge edx, dword ptr[esi + eax] //此时edx是reg1
		jmp NEXT1
		IsEsp_reg1 :
		test eax, eax
		cmovge edx, ebp
		jmp NEXT1

		NEXT1 :
		xor eax, eax
		mov eax, dword ptr[edi + 4]
		//add edi, 4
		cmp eax, VM_CONTEXT_ESP
		je IsEsp_reg2
		test eax, eax
		cmovge ecx, dword ptr[esi + eax] //此时ecx = reg2
		jmp NEXT2
		IsEsp_reg2 :
		test eax, eax
		cmovge ecx, ebp
		jmp NEXT2

		NEXT2 :
		imul ecx, dword ptr[edi + 8] //此时ecx = reg2 * Scale
		//add edi, 4

		add ecx, dword ptr[edi + 12] //此时ecx = reg2 * Scale + Displacement
		//add edi, 4
		add edx, ecx //此时edx = reg2 * Scale + Displacement + reg1

		xor eax, eax
		movzx eax, byte ptr[edi + 16]
		//add edi, 1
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
		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr ds:[edx] , bl
		add edi, 17
		jmp VMCheckESP

		FS_MODE :
		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr fs:[edx] , bl
		add edi, 17
		jmp VMCheckESP

		GS_MODE :
		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr gs:[edx] , bl
		add edi, 17
		jmp VMCheckESP

		SS_MODE :
		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr ss:[edx] , bl
		add edi, 17
		jmp VMCheckESP

		CS_MODE :
		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr cs:[edx] , bl
		add edi, 17
		jmp VMCheckESP

		ES_MODE :
		mov bl, byte ptr[esp]
		add esp, 1
		mov byte ptr es:[edx] , bl
		add edi, 17
		jmp VMCheckESP
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMSaveEsp() {
	_asm {
		mov eax, ebp

		mov dword ptr[esi + VM_CONTEXT_ESP_OFFSET], eax
		add edi, 4
		jmp VMDispatcher
	}
}
#endif


#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMRestoreEsp() {
	_asm {

		mov eax, dword ptr[esi + VM_CONTEXT_ESP_OFFSET]
		mov ebp, eax
		add edi, 4
		jmp VMDispatcher
	}
}
#endif