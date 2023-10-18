#ifndef _LVMPROTECT_PUBLIC
#define _LVMPROTECT_PUBLIC

#include <Windows.h>
#define SHARE_INFO_NAME "share_info"//请勿改动

typedef struct _SHARE_INFO {
	//原始程序的正常原始执行入口
	DWORD64 OriginEntryPoint64;
	DWORD OriginEntryPoint32;

	//壳程序的执行入口偏移
	DWORD StubOriginEntryPointOffest;

	DWORD dwVMOpcodeAreaVA; //虚拟指令字节码域的VA地址
	DWORD dwVMOpcodeAreaSize; //虚拟指令字节码域的大小
	DWORD dwVMEngineCodeAreaVA; //VM引擎的VA地址
	DWORD dwVMEngineCodeAreaSize;//VM引擎的VA大小

}SHARE_INFO;


#define VM_CONTEXT_EAX_OFFSET 0x00
#define VM_CONTEXT_ECX_OFFSET 0x04
#define VM_CONTEXT_EDX_OFFSET 0x08
#define VM_CONTEXT_EBX_OFFSET 0x0C
#define VM_CONTEXT_EBP_OFFSET 0x10
#define VM_CONTEXT_ESI_OFFSET 0x14
#define VM_CONTEXT_EDI_OFFSET 0x18
#define VM_CONTEXT_EFLAGS_OFFSET 0x1C
#define VM_CONTEXT_ESP_OFFSET 0x20

#define VM_CONTEXT_ESP 0x20 //读取ebp真实寄存器，所以对于esp的读写应该是对ebp真实寄存器而不是VMContext来操作

//#define VM_CONTEXT_SIZE 0x20 //VM_CONTEXT结构体大小
#define VM_CONTEXT_SIZE 0x24 //VM_CONTEXT结构体大小


//#define DSSecReg 0x2
#define FSSecReg 0x4
#define GSSecReg 0x8
#define SSSecReg 0x20
#define CSSecReg 0x10
#define ESSecReg 0x1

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