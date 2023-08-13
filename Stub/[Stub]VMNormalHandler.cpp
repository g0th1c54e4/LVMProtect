#include <Windows.h>
#include "../VMInstructionSet.h"

extern DWORD JumpTable[255];
extern VOID WINAPI VMNormalHandlerInit();

//基本Handler使用VM作为前缀，普通Handler使用v作为前缀

#ifdef _WIN64
extern "C" {
	VOID WINAPI vJmp();
	VOID WINAPI vAdd();
	VOID WINAPI vSub();
	VOID WINAPI vInc();
	VOID WINAPI vDec();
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
	VOID WINAPI VMD_POP_MEM32();
	VOID WINAPI VMD_POP_REG32();
	VOID WINAPI vCall();
}
#else
VOID WINAPI vJmp();
VOID WINAPI vAdd();
VOID WINAPI vSub();
VOID WINAPI vInc();
VOID WINAPI vDec();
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
VOID WINAPI VMD_POP_MEM32();
VOID WINAPI VMD_POP_REG32();
VOID WINAPI vCall();
#endif

extern VOID WINAPI VMNormalHandlerInit() {
	JumpTable[VM_JMP] = (DWORD)vJmp;
	return;
}


#ifndef _WIN64
_declspec(naked)
VOID WINAPI vJmp() {
	_asm {
		
	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vAdd() {
	_asm {

	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vSub() {
	_asm {

	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vPush() {
	_asm {

	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMD_POP_REG32() {
	_asm {

	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI VMD_POP_MEM32() {
	_asm {

	}
}
#endif

#ifndef _WIN64
_declspec(naked)
VOID WINAPI vCall() {
	_asm {

	}
}
#endif