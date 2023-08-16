#ifndef _LVMPROTECT_PUBLIC_INSTRUCTIONSET
#define _LVMPROTECT_PUBLIC_INSTRUCTIONSET

//VM虚拟机内部指令(核心)
//        请注意：参数都是由VM栈传递的，如 BYTE reg_offset

#define VMD_PUSH_REG32 0x01  //BYTE reg_offset
//获取reg_offset并通过VM_Context来获取对应真实寄存器的值，并将此值压入VM栈中。

#define VMD_PUSH_IMM32 0x02  //DWORD ImmValue
//将立即数压入VM栈中。

#define VMD_PUSH_MEM32 0x03  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
//先根据段寄存器和寻址参数来计算内存地址，并将从内存地址读取到的数据压入VM栈中。

#define VMD_POP_REG32 0x04  //BYTE reg_offset
//取出VM栈的第一个数值，并将此值写入到对应VM_Context的寄存器中

#define VMD_POP_MEM32 0x05  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
//取出VM栈的第一个数值，并将此值写入到对应的内存地址中

#define VMD_FREE 0x06
//直接释放VM栈的第一个数据

#define VMD_RETN 0x00  //WORD wdReleaseBytes(若不需释放则传0)
//退出虚拟机
//------------------------------------

//无操作数类型
#define VM_PUSHAD 0x07
#define VM_POPAD 0x08
#define VM_PUSHFD 0x09
#define VM_POPFD 0x0A
#define VM_NOP 0x0B
#define VM_CLC 0x0C
#define VM_STC 0x0D
#define VM_CMC 0x0E
#define VM_CLD 0x0F
#define VM_STD 0x10
#define VM_CLI 0x11
#define VM_STI 0x12

//单操作数类型
#define VM_PUSH 0x13
//VM_PUSH只管在VM栈中取出第一个数据(因为数据是在VM栈中找好了的，所以只能是VM栈)并通过ebp寄存器压栈到真实栈就行了
#define VM_POP_REG32 0x25 //BYTE reg_offset
//VM_POP_REG32 只管通过ebp寄存器获取到数据并通过VMcontext写入到对应的寄存器就行了
#define VM_POP_MEM32 0x26 //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
//VM_POP_MEM32 只管通过ebp寄存器获取到数据并写入到对应的内存地址就行了

#define VM_INC 0x15
#define VM_DEC 0x16
#define VM_CALL 0x17
#define VM_JMP 0x18
#define VM_JMP_OFFSET 0x27

//双操作数类型
//#define VM_MOV 0x19
#define VM_ADD 0x1A
#define VM_SUB 0x1B
#define VM_TEST 0x1C
#define VM_LEA 0x1D
#define VM_OR 0x1F
#define VM_SHL 0x20
#define VM_SHR 0x21
#define VM_CMP 0x22
#define VM_AND 0x23
#define VM_XOR 0x24
//多操作数类型
#endif