#ifndef _LVMPROTECT_PUBLIC_INSTRUCTIONSET
#define _LVMPROTECT_PUBLIC_INSTRUCTIONSET

//VM虚拟机内部指令(核心)
//        请注意：参数都是由VM栈传递的

#define VMD_PUSH_REG32 0x01  //BYTE reg_offset
#define VMD_PUSH_REG16 0x02  //BYTE reg_offset
#define VMD_PUSH_REG8H 0x03  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
#define VMD_PUSH_REG8L 0x04  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
//获取reg_offset并通过VM_Context来获取对应真实寄存器的值，并将此值压入VM栈中。
//注意:能够访问高低8位寄存器的只有eax, ebx, ecx 和 edx

#define VMD_PUSH_IMM32 0x05  //DWORD ImmValue
#define VMD_PUSH_IMM16 0x06  //DWORD ImmValue
#define VMD_PUSH_IMM8 0x07  //DWORD ImmValue
//将立即数压入VM栈中。
//如果是8位,16位的立即数，则依然传递32位的立即数，但是根据实际位数来压入VM栈

#define VMD_PUSH_MEM32 0x08  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
#define VMD_PUSH_MEM16 0x09  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
#define VMD_PUSH_MEM8 0x0A  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
//先根据段寄存器和寻址参数来计算内存地址，并将从内存地址读取到的数据压入VM栈中。

#define VMD_POP_REG32 0x0B  //BYTE reg_offset
#define VMD_POP_REG16 0x0C  //BYTE reg_offset
#define VMD_POP_REG8H 0x0D  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
#define VMD_POP_REG8L 0x0E  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
//取出VM栈的第一个数值，并将此值写入到对应VM_Context的寄存器中
//注意:能够访问高低8位寄存器的只有eax, ebx, ecx 和 edx

#define VMD_POP_MEM32 0x0F  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VMD_POP_MEM16 0x10  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VMD_POP_MEM8 0x11  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
//取出VM栈的第一个数值，并将此值写入到对应的内存地址中

#define VMD_FREE 0x12
//直接释放VM栈的第一个数据

#define VMD_RETN 0x13  //WORD wdReleaseBytes(若不需释放则传0)
//退出虚拟机



//------------------------------------

#define VM_UNKNOWN_OPCODE 0x14


#define VM_PUSHAD 0x15
#define VM_POPAD 0x16
#define VM_PUSHFD 0x17
#define VM_POPFD 0x18

#define VM_NOP 0x19

#define VM_CLC 0x1A
#define VM_STC 0x1B
#define VM_CMC 0x1C
#define VM_CLD 0x1D
#define VM_STD 0x1E
#define VM_CLI 0x1F
#define VM_STI 0x20


#define VM_PUSH32 0x21
#define VM_PUSH16 0x22

#define VM_POP_REG32 0x23 //BYTE reg_offset
#define VM_POP_REG16 0x24 //BYTE reg_offset

#define VM_POP_MEM32 0x25 //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VM_POP_MEM16 0x26 //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 


#define VM_CALL 0x27
#define VM_JMP 0x28
#define VM_JMP_OUT 0x29
#define VM_LOOP 0x2A
#define VM_LOOPE 0x2B
#define VM_LOOPNE 0x2C
#define VM_JO 0x2D
#define VM_JNO 0x2E
#define VM_JB 0x2F
//   JB/JC/JNAE
#define VM_JAE 0x30
//   JAE/JNB/JNC
#define VM_JE 0x31
//   JE/JZ
#define VM_JNE 0x32
//   JNE/JNZ
#define VM_JBE 0x33
//   JBE/JNA
#define VM_JA 0x34
//   JA/JNBE
#define VM_JS 0x35
#define VM_JNS 0x36
#define VM_JP 0x37
//   JP/JPE
#define VM_JNP 0x38
//   JNP/JPO
#define VM_JL 0x39
//   JL/JNGE
#define VM_JGE 0x3A
//   JGE/JNL
#define VM_JLE 0x3B
//   JLE/JNG
#define VM_JG 0x3C
//   JG/JNLE
#define VM_JECXZ 0x3D
#define VM_JCXZ 0x3E

#define VM_JO_OUT 0x3F
#define VM_JNO_OUT 0x40
#define VM_JB_OUT 0x41
//   JB/JC/JNAE
#define VM_JAE_OUT 0x42
//   JAE/JNB/JNC
#define VM_JE_OUT 0x43
//   JE/JZ
#define VM_JNE_OUT 0x44
//   JNE/JNZ
#define VM_JBE_OUT 0x45
//   JBE/JNA
#define VM_JA_OUT 0x46
//   JA/JNBE
#define VM_JS_OUT 0x47
#define VM_JNS_OUT 0x48
#define VM_JP_OUT 0x49
//   JP/JPE
#define VM_JNP_OUT 0x4A
//   JNP/JPO
#define VM_JL_OUT 0x4B
//   JL/JNGE
#define VM_JGE_OUT 0x4C
//   JGE/JNL
#define VM_JLE_OUT 0x4D
//   JLE/JNG
#define VM_JG_OUT 0x4E
//   JG/JNLE
#define VM_JECXZ_OUT 0x4F
#define VM_JCXZ_OUT 0x50


//   逻辑运算指令
#define VM_NOR32 0x51
#define VM_NOR16 0x52
#define VM_NOR8 0x53

#define VM_AND32 0x54
#define VM_AND16 0x55
#define VM_AND8 0x56

#define VM_OR32 0x57
#define VM_OR16 0x58
#define VM_OR8 0x59

#define VM_XOR32 0x5A
#define VM_XOR16 0x5B
#define VM_XOR8 0x5C

#define VM_TEST32 0x5D
#define VM_TEST16 0x5E
#define VM_TEST8 0x5F

#define VM_NEG32 0x60 //未完成
#define VM_NEG16 0x61 //未完成
#define VM_NEG8 0x62 //未完成

#define VM_CMP32 0x63
#define VM_CMP16 0x64
#define VM_CMP8 0x65

#define VM_SHL32 0x66
#define VM_SHL16 0x67
#define VM_SHL8 0x68

#define VM_SHR32 0x69
#define VM_SHR16 0x6A
#define VM_SHR8 0x6B

//   逻辑运算指令

#define VM_ADD32 0x6C
#define VM_ADD16 0x6D
#define VM_ADD8 0x6E

#define VM_SUB32 0x6F
#define VM_SUB16 0x70
#define VM_SUB8 0x71

#define VM_LEA 0x72

#define VM_MOVSX 0x73
#define VM_MOVZX 0x74

#define VM_LEAVE 0x75
//以下是需要完成的指令
#define VM_XCHG32 0x76
#define VM_XCHG16 0x77
#define VM_XCHG8 0x78



#endif