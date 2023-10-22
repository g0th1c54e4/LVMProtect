#ifndef _LVMPROTECT_PACKER_VM
#define _LVMPROTECT_PACKER_VM
#include <Windows.h>
#include <vector>
#include "[Packer]VMCodeWrite.h"

//VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize);
//VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA);

typedef struct _PreAnalysis_FuncInfo {

	DWORD dwFuncHead_VirtualAddr; //函数头部的VA地址
	DWORD64 qwFuncHead_BufferAddr_Offset; //函数头部的文件缓冲区地址(偏移)

	DWORD dwFuncTail_VirtualAddr; //函数尾部的VA地址
	DWORD64 qwFuncTail_BufferAddr_Offset; //函数尾部的文件缓冲区地址(偏移)

	BOOL isVCSEHFunc; //是否注册了VC-SEH异常
	DWORD dwVcSehScopeTable_VirtualAddr; //VC-SEH异常ScopeTable的VA地址
	DWORD64 qwVcSehScopeTable_BufferAddr_Offset; //VC-SEH异常ScopeTable的文件缓冲区地址(偏移)

	DWORD dwLastCodeLenght; //函数最后一条指令的长度

	DWORD dwLocalPointerToRawData; //函数所归属的区块文件头偏移
	
} PreAnalysis_FuncInfo;

typedef struct _PreAnalysis_All_ExtensionSearch_FuncInfo { //函数拓展搜索算法(仅应用于All模式)

	DWORD dwFuncAddrVA; //函数的VA地址


} PreAnalysis_All_ExtensionSearch_FuncInfo;

VOID WINAPI LVMProtect_PreAnalysis_SDK(DWORD64 qwSectionStartAddress, DWORD dwLocalPointerToRawData, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSehFuncSize, std::vector<PreAnalysis_FuncInfo>* funcInfo);
VOID WINAPI LVMProtect_PreAnalysis_ALL(DWORD64 qwSectionStartAddress, DWORD dwLocalPointerToRawData, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSehFuncSize, std::vector<PreAnalysis_FuncInfo>* funcInfo);

VOID WINAPI LVMProtect_WriteVMCode(DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD& dwEchoVMBlockNum, DWORD64& lpVCSehVMBlockAreaBuffer, std::vector<PreAnalysis_FuncInfo>* funcInfo);

extern DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);


#endif