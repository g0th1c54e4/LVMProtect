#ifndef _LVMPROTECT_PACKER_VM
#define _LVMPROTECT_PACKER_VM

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

#define LVMPROTECT_BEGIN_SIGNATURE "\xEB\x11\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x42\x65\x67\x69\x6E\x00"
#define LVMPROTECT_BEGIN_SIGNATURE_SIZE 0x13
#define LVMPROTECT_END_SIGNATURE "\xEB\x0F\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x45\x6E\x64\x00"
#define LVMPROTECT_END_SIGNATURE_SIZE 0x11

VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize);
VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA);

BYTE WINAPI GprGetRegOffset(Int64 gprValue);
DWORD WINAPI GetOperandNum(DISASM* pConDisasm);
DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
//如果 onlyReturnLenght 为TRUE，则可以直接给pbVMBlockCode传NULL
DWORD WINAPI Opcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Opcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Opcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI FillMemParam(OPTYPE* pOpType, BYTE* pbVMBlockCode);//返回写入的大小
//方便填写MEM传参

DWORD g_dwAllVMBlockSize = 0;//所有VMBlock的大小总和


#endif