#ifndef _LVMPROTECT_PACKER_BEAENGINE_ASM
#define _LVMPROTECT_PACKER_BEAENGINE_ASM

#include <Windows.h>
#include <vector>

//从区块开始定位，发现到LVMP起始标志时的最后一次发现push ebp的地址即为函数头地址
DWORD64 WINAPI FindSDKFunctionHead(CONST DWORD64 qwLVMPBeginAddress, DWORD64 qwSectionStartAddress, DWORD dwSectionSize, BOOL bFileType);

//从LVMP起始标志开始定位，发现到retn即为函数尾地址
DWORD64 WINAPI FindSDKFunctionTail(CONST DWORD64 qwLVMPBeginAddress, DWORD64 qwSectionStartAddress, DWORD dwSectionSize, BOOL bFileType, DWORD& dwRetnCodeLen);

//从起始地址位置开始定位函数头
DWORD64 WINAPI FindFunctionHead(DWORD64 qwStartFindAddress, DWORD64 qwEndAddress, BOOL bFileType);

//从函数头位置开始定位函数尾
DWORD64 WINAPI FindFunctionTail(DWORD64 qwFuncHeadAddress, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwRetnCodeLen);
DWORD64 WINAPI FindFunctionTailNew(DWORD64 qwFuncHeadAddress, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwRetnCodeLen);

//是否为VC-SEH3异常函数
BOOL WINAPI IsSehFunction(DWORD64 qwFuncHeadAddress, DWORD64 qwFuncTailAddress, DWORD dwVirtualFuncHeadAddress, DWORD dwVirtualFuncTailAddress, BOOL bFileType, DWORD* pdwScopeTableAddr);

//获取VC-SEH3异常函数内用trylevel赋值后Jmp跳转划分的函数地址
VOID WINAPI GetSehFunctionJmpAddr(DWORD64 qwFuncHeadAddress, DWORD64 qwFuncTailAddress, DWORD dwVirtualFuncHeadAddress, DWORD dwVirtualFuncTailAddress, BOOL bFileType, std::vector<DWORD64>* pJmpFuncAddressArray);
#endif