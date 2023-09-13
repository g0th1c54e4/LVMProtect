#ifndef _LVMPROTECT_PACKER_VMCODEWRITE
#define _LVMPROTECT_PACKER_VMCODEWRITE

#include <Windows.h>
#include "../VMInstructionSet.h"
#include <vector>

//------------BeaEngine引擎--Load------------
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

//VM虚拟化指令长度最低要求
#define MIN_ORIGINCODE_SIZE_CONDITION 11U // push/push/ret方式

// LVMProtect标志
#define LVMPROTECT_BEGIN_SIGNATURE "\xEB\x11\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x42\x65\x67\x69\x6E\x00"
#define LVMPROTECT_BEGIN_SIGNATURE_SIZE 0x13
#define LVMPROTECT_END_SIGNATURE "\xEB\x0F\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x45\x6E\x64\x00"
#define LVMPROTECT_END_SIGNATURE_SIZE 0x11

// VMProtect标准标志
#define VMPROTECT_BEGIN_SIGNATURE "\xEB\x10\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x62\x65\x67\x69\x6E\x00"
#define VMPROTECT_BEGIN_SIGNATURE_SIZE 0x12
#define VMPROTECT_END_SIGNATURE "\xEB\x0E\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x65\x6E\x64\x00"
#define VMPROTECT_END_SIGNATURE_SIZE 0x10

//获取对应的真实寄存器偏移
BYTE WINAPI GprGetRegOffset(Int64 gprValue);

//获取对应的真实寄存器偏移(内存版)
DWORD WINAPI GprGetRegOffsetMem(Int64 gprValue);

//获取整条汇编指令的操作数数目
DWORD WINAPI GetOperandNum(DISASM* pConDisasm);

//普通指令虚拟化处理器。如果 onlyReturnLenght 为TRUE，则可以直接给pbVMBlockCode传NULL
DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);

//普通指令虚拟化处理
DWORD WINAPI Opcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Opcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Opcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);

//方便填写MEM的传参。返回写入的大小
DWORD WINAPI FillMemParam(OPTYPE* pOpType, BYTE* pbVMBlockCode);

//构建VM内部指令的VMOpcode
DWORD WINAPI FillPushImmOpcode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, OPTYPE* pOpType);
DWORD WINAPI FillPushRegOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, OPTYPE* pOpType);
DWORD WINAPI FillPopRegOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, OPTYPE* pOpType);
DWORD WINAPI FillPushMemOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, OPTYPE* pOpType);
DWORD WINAPI FillPopMemOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, OPTYPE* pOpType);

//判断8位寄存器的高低位 (0:L 1:H | 即0为低位,1为高位)
BYTE WINAPI JudgeHL8Bit(OPTYPE* pOpType);

//转换为适配于LVMProtect的DWORD型的有符号立即数数值
DWORD WINAPI TransformImmSingleValue(DWORD64 qwImmValue, OPTYPE* pImmOpType, OPTYPE* pDestOpType);

//特殊指令虚拟化处理器。如果 onlyReturnLenght 为TRUE，则可以直接给pbVMBlockCode和lpVMBlockAreaBuffer传NULL
DWORD WINAPI VMSpecialOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);

//特殊指令虚拟化处理
DWORD WINAPI SpecialOpcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI SpecialOpcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI SpecialOpcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);

//计算跳转偏移
DWORD WINAPI JumpOffsetCount(CONST DISASM* conCurrentDisasm, DWORD dwTargetVirtualAddr, DWORD dwCurrentCodeLen);

//未知指令虚拟化处理
DWORD WINAPI VMUnknownOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMEntryAddr, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, BOOL onlyReturnLenght);//专门处理不可模拟指令

//构造DWORD型opcode  (bVMEIPBackTrackBytes本身是虚拟指令总长度)
DWORD WINAPI FillVMOpcode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, WORD wdVMOpcode);

//获取操作数大小对应的字节数(0x04,0x02,0x01)
BYTE WINAPI GetOpSizeBytes(OPTYPE* pOpType);


typedef struct _FillBackVCSeh3VMCodeInfo {
	DWORD64 qwTargetCheckEIP;
	DWORD* pdwFillVMCodeAddr;//对应字节码的VA
}FillBackVCSeh3VMCodeInfo;

typedef struct _ScopeFunc {
	DWORD dwFuncAddr;
	DWORD* pdwScopeFuncAddr;
}ScopeFunc;

//专门处理VC-SEH3异常处理函数的虚拟化处理器。

VOID WINAPI VMOpcodeProcessor_VCSEH3(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, DWORD64 qwScopeTableAddr, std::vector<DWORD64>* JmpFuncAddressArray, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, PDWORD& pdwVMBlockCodeIndex, DWORD64 lpBuffer, std::vector<FillBackVCSeh3VMCodeInfo>* fillBackVCSeh3Array, PBYTE& lpVCSeh3VMBlockAreaBuffer);
DWORD WINAPI VMOpcodeProcessor_VCSEH3_Pre(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, DWORD64 qwScopeTableAddr, std::vector<DWORD64>* JmpFuncAddressArray, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD* pdwVMBlockCodeIndex,DWORD64 lpBuffer);

//专门处理VC-SEH3异常处理函数的单个流程的虚拟化处理。(搭配VMOpcodeProcessor_VCSEH3)
//IsFilterOrHandler:TRUE  ==>  Filter
//IsFilterOrHandler:FALSE  ==>  Handler
VOID WINAPI SingleVMOpcodeWrite(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, PDWORD& pdwVMBlockCodeIndex, DWORD64 lpBuffer, BOOL IsFilterOrHandler, std::vector<FillBackVCSeh3VMCodeInfo>* fillBackVCSeh3Array, DWORD* pdwScopeTableFuncAddr, PBYTE& lpVCSeh3VMBlockAreaBuffer);
DWORD WINAPI SingleVMOpcodePreAnalysis(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD* pdwVMBlockCodeIndex, DWORD64 lpBuffer, BOOL IsFilterOrHandler);


#endif