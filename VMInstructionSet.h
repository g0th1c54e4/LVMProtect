#ifndef _LVMPROTECT_PUBLIC_INSTRUCTIONSET
#define _LVMPROTECT_PUBLIC_INSTRUCTIONSET

//-------内部Handler字节码
/*
#define VM_Entry 0x01
#define VM_Begin 0x02
#define VM_Exit 0x03
*/
//-------普通Handler字节码

//无操作数类型
#define VM_PUSHAD 0x61
#define VM_POPAD 0x62
#define VM_PUSHFD 0x63
#define VM_POPFD 0x64
#define VM_NOP 0x65

//单操作数类型
#define VM_PUSH_MEM32 0x81
#define VM_PUSH_REG32 0x82
#define VM_PUSH_IMM32 0x83

#define VM_POP_MEM32 0x84
#define VM_POP_REG32 0x85

#define VM_INC_REG32 0x86
#define VM_INC_MEM32 0x87

#define VM_DEC_REG32 0x88
#define VM_DEC_MEM32 0x89

#define VM_CALL
#define VM_JMP
#define VM_JCC//

//双操作数类型
#define VM_MOV_REG32_REG32 0xA1
#define VM_MOV_REG32_IMM32 0xA2
#define VM_MOV_REG32_MEM32 0xA3
#define VM_MOV_MEM32_REG32 0xA4
#define VM_MOV_MEM32_IMM32 0xA5

#define VM_ADD_REG32_IMM32 0xA6
#define VM_ADD_REG32_MEM32 0xA7
#define VM_ADD_REG32_REG32 0xA8
#define VM_ADD_MEM32_REG32 0xA9
#define VM_ADD_MEM32_IMM32 0xAA

#define VM_SUB_REG32_IMM32 0xAB
#define VM_SUB_REG32_MEM32 0xAC
#define VM_SUB_REG32_REG32 0xAD
#define VM_SUB_MEM32_REG32 0xAE
#define VM_SUB_MEM32_IMM32 0xAF

#define VM_TEST_REG32_REG32 0xB0
#define VM_TEST_REG32_IMM32 0xB1
#define VM_TEST_MEM32_REG32 0xB2
#define VM_TEST_MEM32_IMM32 0xB3

#define VM_LEA
#define VM_OR
#define VM_SHL
#define VM_SHR
#define VM_CMP
#define VM_AND
#define VM_XOR
//多操作数类型


#endif