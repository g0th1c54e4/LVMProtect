#include <Windows.h>
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

extern DWORD JumpTable[0xFFFF];
extern VOID WINAPI VMControlHandlerInit();
extern VOID WINAPI VMDispatcher();

//基本Handler使用VM作为前缀，普通Handler使用v作为前缀

#ifdef _WIN64
extern "C" {
	VOID WINAPI vJmp();
	VOID WINAPI vJmp_Out();

	VOID WINAPI vCall();

	VOID WINAPI vLoop();
	VOID WINAPI vLoope();
	VOID WINAPI vLoopne();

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
	VOID WINAPI vJcxz();

	VOID WINAPI vJe_Out();
	VOID WINAPI vJne_Out();
	VOID WINAPI vJb_Out();
	VOID WINAPI vJae_Out();
	VOID WINAPI vJa_Out();
	VOID WINAPI vJg_Out();
	VOID WINAPI vJo_Out();
	VOID WINAPI vJno_Out();
	VOID WINAPI vJbe_Out();
	VOID WINAPI vJs_Out();
	VOID WINAPI vJns_Out();
	VOID WINAPI vJp_Out();
	VOID WINAPI vJnp_Out();
	VOID WINAPI vJl_Out();
	VOID WINAPI vJle_Out();
	VOID WINAPI vJge_Out();
	VOID WINAPI vJecxz_Out();
	VOID WINAPI vJcxz_Out();
}
#else
VOID WINAPI vJmp();
VOID WINAPI vJmp_Out();

VOID WINAPI vCall();

VOID WINAPI vLoop();
VOID WINAPI vLoope();
VOID WINAPI vLoopne();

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
VOID WINAPI vJcxz();

VOID WINAPI vJe_Out();
VOID WINAPI vJne_Out();
VOID WINAPI vJb_Out();
VOID WINAPI vJae_Out();
VOID WINAPI vJa_Out();
VOID WINAPI vJg_Out();
VOID WINAPI vJo_Out();
VOID WINAPI vJno_Out();
VOID WINAPI vJbe_Out();
VOID WINAPI vJs_Out();
VOID WINAPI vJns_Out();
VOID WINAPI vJp_Out();
VOID WINAPI vJnp_Out();
VOID WINAPI vJl_Out();
VOID WINAPI vJle_Out();
VOID WINAPI vJge_Out();
VOID WINAPI vJecxz_Out();
VOID WINAPI vJcxz_Out();

#endif

VOID WINAPI VMControlHandlerInit() {
	JumpTable[VM_JMP] = (DWORD)vJmp;
	JumpTable[VM_JMP_OUT] = (DWORD)vJmp_Out;

	JumpTable[VM_CALL] = (DWORD)vCall;

	JumpTable[VM_LOOP] = (DWORD)vLoop;
	JumpTable[VM_LOOPE] = (DWORD)vLoope;
	JumpTable[VM_LOOPNE] = (DWORD)vLoopne;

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
	JumpTable[VM_JCXZ] = (DWORD)vJcxz;

	JumpTable[VM_JE_OUT] = (DWORD)vJe_Out;
	JumpTable[VM_JNE_OUT] = (DWORD)vJne_Out;
	JumpTable[VM_JB_OUT] = (DWORD)vJb_Out;
	JumpTable[VM_JAE_OUT] = (DWORD)vJae_Out;
	JumpTable[VM_JA_OUT] = (DWORD)vJa_Out;
	JumpTable[VM_JG_OUT] = (DWORD)vJg_Out;
	JumpTable[VM_JO_OUT] = (DWORD)vJo_Out;
	JumpTable[VM_JNO_OUT] = (DWORD)vJno_Out;
	JumpTable[VM_JBE_OUT] = (DWORD)vJbe_Out;
	JumpTable[VM_JS_OUT] = (DWORD)vJs_Out;
	JumpTable[VM_JNS_OUT] = (DWORD)vJns_Out;
	JumpTable[VM_JP_OUT] = (DWORD)vJp_Out;
	JumpTable[VM_JNP_OUT] = (DWORD)vJnp_Out;
	JumpTable[VM_JL_OUT] = (DWORD)vJl_Out;
	JumpTable[VM_JLE_OUT] = (DWORD)vJle_Out;
	JumpTable[VM_JGE_OUT] = (DWORD)vJge_Out;
	JumpTable[VM_JECXZ_OUT] = (DWORD)vJecxz_Out;
	JumpTable[VM_JCXZ_OUT] = (DWORD)vJcxz_Out;
}

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJmp_Out() {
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
VOID WINAPI vJmp() {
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
		mov eax, dword ptr[esi + VM_CONTEXT_ECX_OFFSET]
		xor ebx, ebx
		cmp eax, 0
		cmove ebx, dword ptr[esp]

		add esp, 4
		add edi, ebx

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJcxz() {
	_asm {
		mov ax, word ptr[esi + VM_CONTEXT_ECX_OFFSET]
		xor ebx, ebx
		cmp ax, 0
		cmove ebx, dword ptr[esp]

		add esp, 4
		add edi, ebx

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
VOID WINAPI vJo_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovo eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE:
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
VOID WINAPI vJno_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovno eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJb_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovb eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJae_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovae eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJe_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmove eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJne_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovne eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJbe_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovbe eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJa_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmova eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJs_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovs eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJns_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovns eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJp_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovp eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJnp_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovnp eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJl_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovl eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJge_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovge eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJle_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovle eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJg_Out() {
	_asm {
		xor eax, eax
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovg eax, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		add esp, 4

		//此时eax要么是0,要么是正确的跳转地址
		cmp eax, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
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
VOID WINAPI vJecxz_Out() {
	_asm {
		mov eax, dword ptr[esi + VM_CONTEXT_ECX_OFFSET]
		xor ebx, ebx
		cmp eax, 0
		cmove ebx, dword ptr[esp]

		add esp, 4

		cmp ebx, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
		sub ebp, 4
		mov dword ptr[ebp], ebx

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
VOID WINAPI vJcxz_Out() {
	_asm {
		mov ax, word ptr[esi + VM_CONTEXT_ECX_OFFSET]
		xor ebx, ebx
		cmp ax, 0
		cmove ebx, dword ptr[esp]

		add esp, 4

		cmp ebx, 0
		jne CONTINUE

		jmp VMDispatcher

		CONTINUE :
		sub ebp, 4
		mov dword ptr[ebp], ebx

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

//  ---------------------
#ifndef _WIN64
_declspec(naked)
VOID WINAPI vLoop() {
	_asm {
		
		mov eax, dword ptr[esi + VM_CONTEXT_ECX_OFFSET]
		sub eax, 1
		mov dword ptr[esi + VM_CONTEXT_ECX_OFFSET], eax
		xor ebx, ebx
		cmp eax, 0
		cmovne ebx,dword ptr[esp]

		add esp, 4
		add edi, ebx

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vLoope() {
	_asm {
		mov eax, dword ptr[esi + VM_CONTEXT_ECX_OFFSET]
		sub eax, 1
		mov dword ptr[esi + VM_CONTEXT_ECX_OFFSET], eax
		xor ebx, ebx
		cmp eax, 0
		je END
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmove ebx, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]

		END:
		add esp, 4
		add edi, ebx

		jmp VMDispatcher
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vLoopne() {
	_asm {
		mov eax, dword ptr[esi + VM_CONTEXT_ECX_OFFSET]
		sub eax, 1
		mov dword ptr[esi + VM_CONTEXT_ECX_OFFSET], eax
		xor ebx, ebx
		cmp eax, 0
		je END
		push dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]
		popfd
		cmovne ebx, dword ptr[esp]
		pushfd
		pop dword ptr[esi + VM_CONTEXT_EFLAGS_OFFSET]

		END:
		add esp, 4
		add edi, ebx

		jmp VMDispatcher
	}
}
#endif