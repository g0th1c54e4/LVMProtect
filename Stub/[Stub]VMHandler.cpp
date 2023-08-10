#include <Windows.h>
#include "../VMInstructionSet.h"

#ifdef _WIN64
extern "C" {
	VOID WINAPI VMEntry();
	VOID WINAPI VMDispatcher();
	VOID WINAPI VMExit();
	VOID WINAPI VMBegin();
	VOID WINAPI VMCheckESP();
}
#else
VOID WINAPI VMEntry();
VOID WINAPI VMDispatcher();
VOID WINAPI VMExit();
VOID WINAPI VMBegin();
VOID WINAPI VMCheckESP();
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
		mov dword ptr[esi + 0x1C], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //ebp
		mov dword ptr[esi + 0x10], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //edi
		mov dword ptr[esi + 0x18], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //esi
		mov dword ptr[esi + 0x14], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //edx
		mov dword ptr[esi + 0x08], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //ecx
		mov dword ptr[esi + 0x04], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //ebx
		mov dword ptr[esi + 0x0C], eax
		add ebp, 4

		mov eax, dword ptr[ebp] //eax
		mov dword ptr[esi + 0x00], eax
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
		lea edi, dword ptr[esi + 1]

		//判断环节
		
		_emit(0xCC)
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
VOID WINAPI VMExit() {
	_asm {

	}
}
#endif