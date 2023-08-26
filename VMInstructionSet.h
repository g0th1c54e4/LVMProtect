#ifndef _LVMPROTECT_PUBLIC_INSTRUCTIONSET
#define _LVMPROTECT_PUBLIC_INSTRUCTIONSET

//VM虚拟机内部指令(核心)
//        请注意：参数都是由VM栈传递的

#define VMD_PUSH_REG32 0x01  //BYTE reg_offset
#define VMD_PUSH_REG16 0x52  //BYTE reg_offset
#define VMD_PUSH_REG8H 0x53  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
#define VMD_PUSH_REG8L 0x54  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
//获取reg_offset并通过VM_Context来获取对应真实寄存器的值，并将此值压入VM栈中。
//注意:能够访问高低8位寄存器的只有eax, ebx, ecx 和 edx

#define VMD_PUSH_IMM32 0x02  //DWORD ImmValue
#define VMD_PUSH_IMM16 0x67  //DWORD ImmValue
#define VMD_PUSH_IMM8 0x68  //DWORD ImmValue
//将立即数压入VM栈中。
//如果是8位,16位的立即数，则依然传递32位的立即数，但是根据实际位数来压入VM栈

#define VMD_PUSH_MEM32 0x03  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
#define VMD_PUSH_MEM16 0x55  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
#define VMD_PUSH_MEM8 0x56  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
//先根据段寄存器和寻址参数来计算内存地址，并将从内存地址读取到的数据压入VM栈中。

#define VMD_POP_REG32 0x04  //BYTE reg_offset
#define VMD_POP_REG16 0x57  //BYTE reg_offset
#define VMD_POP_REG8H 0x58  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
#define VMD_POP_REG8L 0x59  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
//取出VM栈的第一个数值，并将此值写入到对应VM_Context的寄存器中
//注意:能够访问高低8位寄存器的只有eax, ebx, ecx 和 edx

#define VMD_POP_MEM32 0x05  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VMD_POP_MEM16 0x5A  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VMD_POP_MEM8 0x5B  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
//取出VM栈的第一个数值，并将此值写入到对应的内存地址中

#define VMD_FREE 0x06
//直接释放VM栈的第一个数据

#define VMD_RETN 0x00  //WORD wdReleaseBytes(若不需释放则传0)
//退出虚拟机



//------------------------------------

#define VM_UNKNOWN_OPCODE 0x3A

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
#define VM_PUSH32 0x13
#define VM_PUSH16 0x60

#define VM_POP_REG32 0x25 //BYTE reg_offset
#define VM_POP_REG16 0x5C //BYTE reg_offset

#define VM_POP_MEM32 0x26 //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VM_POP_MEM16 0x5F //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 

//#define VM_INC 0x15
//#define VM_DEC 0x16

#define VM_CALL 0x17
#define VM_JMP 0x18
#define VM_JMP_OUT 0x40
#define VM_LOOP 0x88
#define VM_LOOPE 0x89
#define VM_LOOPNE 0x8A
#define VM_JO 0x28
#define VM_JNO 0x29
#define VM_JB 0x2A
//   JB/JC/JNAE
#define VM_JAE 0x2B
//   JAE/JNB/JNC
#define VM_JE 0x2C
//   JE/JZ
#define VM_JNE 0x2D
//   JNE/JNZ
#define VM_JBE 0x2E
//   JBE/JNA
#define VM_JA 0x2F
//   JA/JNBE
#define VM_JS 0x30
#define VM_JNS 0x31
#define VM_JP 0x32
//   JP/JPE
#define VM_JNP 0x33
//   JNP/JPO
#define VM_JL 0x34
//   JL/JNGE
#define VM_JGE 0x35
//   JGE/JNL
#define VM_JLE 0x36
//   JLE/JNG
#define VM_JG 0x37
//   JG/JNLE
#define VM_JECXZ 0x3B
#define VM_JCXZ 0x8B

#define VM_JO_OUT 0x41
#define VM_JNO_OUT 0x42
#define VM_JB_OUT 0x43
//   JB/JC/JNAE
#define VM_JAE_OUT 0x44
//   JAE/JNB/JNC
#define VM_JE_OUT 0x45
//   JE/JZ
#define VM_JNE_OUT 0x46
//   JNE/JNZ
#define VM_JBE_OUT 0x47
//   JBE/JNA
#define VM_JA_OUT 0x48
//   JA/JNBE
#define VM_JS_OUT 0x49
#define VM_JNS_OUT 0x4A
#define VM_JP_OUT 0x4B
//   JP/JPE
#define VM_JNP_OUT 0x4C
//   JNP/JPO
#define VM_JL_OUT 0x4D
//   JL/JNGE
#define VM_JGE_OUT 0x4E
//   JGE/JNL
#define VM_JLE_OUT 0x4F
//   JLE/JNG
#define VM_JG_OUT 0x50
//   JG/JNLE
#define VM_JECXZ_OUT 0x51
#define VM_JCXZ_OUT 0x8C


//双操作数类型

//   逻辑运算指令
#define VM_NOR32 0x63
#define VM_NOR16 0x64
#define VM_NOR8 0x65

#define VM_AND32 0x70
#define VM_AND16 0x71
#define VM_AND8 0x72

#define VM_OR32 0x73
#define VM_OR16 0x74
#define VM_OR8 0x75

#define VM_XOR32 0x76
#define VM_XOR16 0x77
#define VM_XOR8 0x78

#define VM_TEST32 0x79
#define VM_TEST16 0x7A
#define VM_TEST8 0x7B

#define VM_NEG32 0x7F //未完成
#define VM_NEG16 0x80 //未完成
#define VM_NEG8 0x81 //未完成

#define VM_CMP32 0x7C
#define VM_CMP16 0x7D
#define VM_CMP8 0x7E

#define VM_SHL32 0x82
#define VM_SHL16 0x83
#define VM_SHL8 0x84

#define VM_SHR32 0x85
#define VM_SHR16 0x86
#define VM_SHR8 0x87

//   逻辑运算指令

#define VM_ADD32 0x1A
#define VM_ADD16 0x61
#define VM_ADD8 0x62

#define VM_SUB32 0x1B
#define VM_SUB16 0x64
#define VM_SUB8 0x63

//#define VM_TEST 0x1C
#define VM_LEA 0x1D
//#define VM_SHL 0x20
//#define VM_SHR 0x21
//#define VM_CMP 0x22

#define VM_MOVSX 0x38
#define VM_MOVZX 0x39


#endif