#ifndef _LVMPROTECT_PUBLIC
#define _LVMPROTECT_PUBLIC

#include <Windows.h>
#define SHARE_INFO_NAME "share_info"//请勿改动
#define SECTION_NAME_32 ".LM32"
#define SECTION_NAME_64 ".LM64"

typedef struct _SHARE_INFO {
	//原始程序的正常原始执行入口
	DWORD64 OriginEntryPoint64;
	DWORD OriginEntryPoint32;

	//壳程序的执行入口偏移
	DWORD StubOriginEntryPointOffest;
}SHARE_INFO;

/*
typedef struct _VM_CONTEXT32 {
	DWORD EAX; //0x00
	DWORD ECX; //0x04
	DWORD EDX; //0x08
	DWORD EBX; //0x0C
	DWORD EBP; //0x10
	DWORD ESI; //0x14
	DWORD EDI; //0x18

	DWORD EFlags; //0x1C
}VM_CONTEXT32;
*/


#endif