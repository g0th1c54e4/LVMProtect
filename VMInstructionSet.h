#ifndef _LVMPROTECT_PUBLIC_INSTRUCTIONSET
#define _LVMPROTECT_PUBLIC_INSTRUCTIONSET

//VM虚拟机内部指令(核心)
//        请注意：参数都是由VM栈传递的

#define VMD_PUSH_REG32 0x0001  //BYTE reg_offset
#define VMD_PUSH_REG16 0x0002  //BYTE reg_offset
#define VMD_PUSH_REG8H 0x0003  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
#define VMD_PUSH_REG8L 0x0004  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
//获取reg_offset并通过VM_Context来获取对应真实寄存器的值，并将此值压入VM栈中。
//注意:能够访问高低8位寄存器的只有eax, ebx, ecx 和 edx

#define VMD_PUSH_IMM32 0x0005  //DWORD ImmValue
#define VMD_PUSH_IMM16 0x0006  //DWORD ImmValue
#define VMD_PUSH_IMM8 0x0007  //DWORD ImmValue
//将立即数压入VM栈中。
//如果是8位,16位的立即数，则依然传递32位的立即数，但是根据实际位数来压入VM栈

#define VMD_PUSH_MEM32 0x0008  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
#define VMD_PUSH_MEM16 0x0009  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
#define VMD_PUSH_MEM8 0x000A  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex
//先根据段寄存器和寻址参数来计算内存地址，并将从内存地址读取到的数据压入VM栈中。

#define VMD_POP_REG32 0x000B  //BYTE reg_offset
#define VMD_POP_REG16 0x000C  //BYTE reg_offset
#define VMD_POP_REG8H 0x000D  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
#define VMD_POP_REG8L 0x000E  //BYTE reg_offset(只能是eax, ebx, ecx 和 edx)
//取出VM栈的第一个数值，并将此值写入到对应VM_Context的寄存器中
//注意:能够访问高低8位寄存器的只有eax, ebx, ecx 和 edx

#define VMD_POP_MEM32 0x000F  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VMD_POP_MEM16 0x0010  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VMD_POP_MEM8 0x0011  //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
//取出VM栈的第一个数值，并将此值写入到对应的内存地址中

#define VMD_FREE 0x0012
//直接释放VM栈的第一个数据

#define VMD_RETN 0x0013  //WORD wdReleaseBytes(若不需释放则传0)
//退出虚拟机

#define VMD_UPDATEESP 0x0079 //未完成
//将指向真实堆栈的ebp寄存器的值复制到vmcontext中

#define VMD_RESTOREESP 0x007A //未完成
//将vmcontext中的VM_ESP复制回指向真实堆栈的ebp寄存器中

//------------------------------------

#define VM_UNKNOWN_OPCODE 0x0014


#define VM_PUSHAD 0x0015
#define VM_POPAD 0x0016
#define VM_PUSHFD 0x0017
#define VM_POPFD 0x0018

#define VM_NOP 0x0019

#define VM_CLC 0x001A
#define VM_STC 0x001B
#define VM_CMC 0x001C
#define VM_CLD 0x001D
#define VM_STD 0x001E
#define VM_CLI 0x001F
#define VM_STI 0x0020


#define VM_PUSH32 0x0021
#define VM_PUSH16 0x0022

#define VM_POP_REG32 0x0023 //BYTE reg_offset
#define VM_POP_REG16 0x0024 //BYTE reg_offset

#define VM_POP_MEM32 0x0025 //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 
#define VM_POP_MEM16 0x0026 //DWORD BaseReg_offset(无参则传-1), DWORD IndexReg_offset(无参则传-1), DWORD Scale(无参则传1), DWORD Displacement(无参则传0), BYTE secRegIndex 


#define VM_CALL 0x0027
#define VM_JMP 0x0028
#define VM_JMP_OUT 0x0029
#define VM_LOOP 0x002A
#define VM_LOOPE 0x002B
#define VM_LOOPNE 0x002C
#define VM_JO 0x002D
#define VM_JNO 0x002E
//   JB/JC/JNAE
#define VM_JB 0x002F
//   JAE/JNB/JNC
#define VM_JAE 0x0030
//   JE/JZ
#define VM_JE 0x0031
//   JNE/JNZ
#define VM_JNE 0x0032
//   JBE/JNA
#define VM_JBE 0x0033
//   JA/JNBE
#define VM_JA 0x0034

#define VM_JS 0x0035
#define VM_JNS 0x0036
//   JP/JPE
#define VM_JP 0x0037
//   JNP/JPO
#define VM_JNP 0x0038
//   JL/JNGE
#define VM_JL 0x0039
//   JGE/JNL
#define VM_JGE 0x003A
//   JLE/JNG
#define VM_JLE 0x003B
//   JG/JNLE
#define VM_JG 0x003C
#define VM_JECXZ 0x003D
#define VM_JCXZ 0x003E

// - - - - - -  - - - - -

#define VM_JO_OUT 0x003F
#define VM_JNO_OUT 0x0040
//   JB/JC/JNAE
#define VM_JB_OUT 0x0041
//   JAE/JNB/JNC
#define VM_JAE_OUT 0x0042
//   JE/JZ
#define VM_JE_OUT 0x0043
//   JNE/JNZ
#define VM_JNE_OUT 0x0044
//   JBE/JNA
#define VM_JBE_OUT 0x0045
//   JA/JNBE
#define VM_JA_OUT 0x0046

#define VM_JS_OUT 0x0047
#define VM_JNS_OUT 0x0048
//   JP/JPE
#define VM_JP_OUT 0x0049
//   JNP/JPO
#define VM_JNP_OUT 0x004A
//   JL/JNGE
#define VM_JL_OUT 0x004B
//   JGE/JNL
#define VM_JGE_OUT 0x004C
//   JLE/JNG
#define VM_JLE_OUT 0x004D
//   JG/JNLE
#define VM_JG_OUT 0x004E
#define VM_JECXZ_OUT 0x004F
#define VM_JCXZ_OUT 0x0050


//   逻辑运算指令
#define VM_NOR32 0x0051
#define VM_NOR16 0x0052
#define VM_NOR8 0x0053

#define VM_AND32 0x0054
#define VM_AND16 0x0055
#define VM_AND8 0x0056

#define VM_OR32 0x0057
#define VM_OR16 0x0058
#define VM_OR8 0x0059

#define VM_XOR32 0x005A
#define VM_XOR16 0x005B
#define VM_XOR8 0x005C

#define VM_TEST32 0x005D
#define VM_TEST16 0x005E
#define VM_TEST8 0x005F

#define VM_NEG32 0x0060 //未完成
#define VM_NEG16 0x0061 //未完成
#define VM_NEG8 0x0062 //未完成

#define VM_CMP32 0x0063
#define VM_CMP16 0x0064
#define VM_CMP8 0x0065

#define VM_SHL32 0x0066
#define VM_SHL16 0x0067
#define VM_SHL8 0x0068

#define VM_SHR32 0x0069
#define VM_SHR16 0x006A
#define VM_SHR8 0x006B

//   逻辑运算指令

#define VM_ADD32 0x006C
#define VM_ADD16 0x006D
#define VM_ADD8 0x006E

#define VM_SUB32 0x006F
#define VM_SUB16 0x0070
#define VM_SUB8 0x0071

#define VM_LEA 0x0072

#define VM_MOVSX 0x0073
#define VM_MOVZX 0x0074

#define VM_LEAVE 0x0075
//以下是需要完成的指令
#define VM_XCHG32 0x0076
#define VM_XCHG16 0x0077
#define VM_XCHG8 0x0078



#endif