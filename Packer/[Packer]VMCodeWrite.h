#ifndef _LVMPROTECT_PACKER_VMCODEWRITE
#define _LVMPROTECT_PACKER_VMCODEWRITE

#include <Windows.h>
#include "../VMInstructionSet.h"

//------------BeaEngine--Load------------
#define BEA_ENGINE_STATIC
#define BEA_USE_STDCALL
#ifdef __cplusplus
extern "C" {
#endif
#include "..\BeaEngine\headers\BeaEngine.h"
#pragma comment(lib, "..\\BeaEngine\\dll_x64\\BeaEngine.lib")
#ifdef __cplusplus
};
#endif
//---------------------------------------
#define OP32 32
#define OP16 16
#define OP8 8

//LVMP标志
#define LVMPROTECT_BEGIN_SIGNATURE "\xEB\x11\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x42\x65\x67\x69\x6E\x00"
#define LVMPROTECT_BEGIN_SIGNATURE_SIZE 0x13
#define LVMPROTECT_END_SIGNATURE "\xEB\x0F\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x45\x6E\x64\x00"
#define LVMPROTECT_END_SIGNATURE_SIZE 0x11

//VMP标准标志
#define VMPROTECT_BEGIN_SIGNATURE "\xEB\x10\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x62\x65\x67\x69\x6E\x00"
#define VMPROTECT_BEGIN_SIGNATURE_SIZE 0x12
#define VMPROTECT_END_SIGNATURE "\xEB\x0E\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x65\x6E\x64\x00"
#define VMPROTECT_END_SIGNATURE_SIZE 0x10

BYTE WINAPI GprGetRegOffset(Int64 gprValue);
DWORD WINAPI GprGetRegOffsetMem(Int64 gprValue);
DWORD WINAPI GetOperandNum(DISASM* pConDisasm);
DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
//如果 onlyReturnLenght 为TRUE，则可以直接给pbVMBlockCode传NULL
DWORD WINAPI Opcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Opcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Opcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI FillMemParam(OPTYPE* pOpType, BYTE* pbVMBlockCode); //返回写入的大小
//方便填写MEM的传参

BYTE WINAPI FillPushImmOpcode(OPTYPE* pOpType);
BYTE WINAPI FillPushRegOpCode(OPTYPE* pOpType);
BYTE WINAPI FillPopRegOpCode(OPTYPE* pOpType);
BYTE WINAPI FillPushMemOpCode(OPTYPE* pOpType);
BYTE WINAPI FillPopMemOpCode(OPTYPE* pOpType);
BYTE WINAPI JudgeHL8Bit(OPTYPE* pOpType); //0:L 1:H
DWORD WINAPI TransformImmSingleValue(DWORD64 qwImmValue, OPTYPE* pImmOpType, OPTYPE* pDestOpType);//转换为适配于LVMProtect的DWORD型的有符号立即数数值


DWORD WINAPI VMSpecialOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
//如果 onlyReturnLenght 为TRUE，则可以直接给pbVMBlockCode和lpVMBlockAreaBuffer传NULL
DWORD WINAPI SpecialOpcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI SpecialOpcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI SpecialOpcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);

DWORD WINAPI JumpOffsetCount(CONST DISASM* conCurrentDisasm, DWORD dwTargetVirtualAddr, DWORD dwCurrentCodeLen);

DWORD WINAPI VMUnknownOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMEntryAddr, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, BOOL onlyReturnLenght);//专门处理不可模拟指令

#endif