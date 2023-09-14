#include <Windows.h>
#include <iostream>
#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include "[Packer]BeaEngine_Asm.h"
using namespace std;

DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	DWORD dwOperandNum = GetOperandNum(pConDisasm);//获取操作数数量
	DWORD dwVMBlockCodeLen = 0;
	switch (dwOperandNum) {
	case 0://无操作数
		dwVMBlockCodeLen = Opcode0OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	case 1://单操作数
		dwVMBlockCodeLen = Opcode1OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	case 2://双操作数
		dwVMBlockCodeLen = Opcode2OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	}
	return dwVMBlockCodeLen;
}

DWORD WINAPI VMSpecialOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	//dwFuncHeadVA及dwFuncTailVA为0时，则调用是从JumpOffsetCount来的
	DWORD dwOperandNum = GetOperandNum(pConDisasm);//获取操作数数量
	DWORD dwVMBlockCodeLen = 0;
	switch (dwOperandNum) {
	case 0://无操作数
		dwVMBlockCodeLen = SpecialOpcode0OperandHandle(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
		break;
	case 1://单操作数
		dwVMBlockCodeLen = SpecialOpcode1OperandHandle(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
		break;
	case 2://双操作数
		dwVMBlockCodeLen = SpecialOpcode2OperandHandle(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
		break;
	}
	return dwVMBlockCodeLen;
}

DWORD WINAPI VMUnknownOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMEntryAddr, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, BOOL onlyReturnLenght){
	BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
	if (onlyReturnLenght == TRUE) { return (12 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1); }

	*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
	*(DWORD*)(pbVMBlockCode + 4) = (DWORD)(dwVMBlockCodeVirtualAddress + 12); //要跳转的地址

	*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_UNKNOWN_OPCODE);

	*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 12 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1); //写入下一个字节码的位置
	*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
	RtlCopyMemory((pbVMBlockCode + 12 + dwOriginCodelen), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
	RtlCopyMemory((LPVOID)(pbVMBlockCode + 12), (LPVOID)pConDisasm->EIP, dwOriginCodelen);

	return (12 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1);
}

DWORD WINAPI VMOpcodeProcessor_VCSEH3_Pre(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, DWORD64 qwScopeTableAddr, std::vector<DWORD64>* JmpFuncAddressArray, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD* pdwVMBlockCodeIndex, DWORD64 lpBuffer) {
	//目前只能处理__try/__except,还无法处理__try/__finally
	//我们要做的就是把Filter和Handler的VM_EntryStub都换到其他地方(更换ScopeTable地址),然后常规地翻译成虚拟字节码
	//然后返回让VMOpcodeWriteEngine接着处理整个函数就可以了
	//所以你只管处理Filter和Handler就可以了
	DWORD* pdwScopeTable = (DWORD*)qwScopeTableAddr;
	DWORD dwSize = 0;

	std::vector<DWORD> FilterFuncAddrArray;
	std::vector<DWORD> HandlerFuncAddrArray;
	for (UINT i = 0, uCount = 0; i < 50; i++) { //默认检测前50条DWORD
		if ((pdwScopeTable[i] >= dwVirtualFuncHeadAddr) && (pdwScopeTable[i] <= dwVirtualFuncTailAddr)) {
			uCount += 1;
			if (uCount % 2 == 0) {
				HandlerFuncAddrArray.push_back(pdwScopeTable[i]);
			}
			else {
				FilterFuncAddrArray.push_back(pdwScopeTable[i]);
			}

		}
	}
	//先处理Fliter Function
	for (UINT i = 0; i < FilterFuncAddrArray.size(); i++) {
		DWORD64 qwFilterFuncHeadAddr = (DWORD64)RVAToFOA32(pNt, FilterFuncAddrArray[i] - pNt->OptionalHeader.ImageBase) + lpBuffer;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwFilterFuncTailAddr = FindFunctionTail(qwFilterFuncHeadAddr, qwFuncTailAddr, bFileType, dwRetnCodeLen);
		if (qwFilterFuncTailAddr == 0) { return 0; }
		// 函数大小: (qwFilterFuncTailAddr + dwRetnCodeLen) - qwFilterFuncHeadAddr
		DWORD dwVirtualFilterTailFuncAddr = FilterFuncAddrArray[i] + ((qwFilterFuncTailAddr + dwRetnCodeLen) - qwFilterFuncHeadAddr);
		dwSize += SingleVMOpcodePreAnalysis(qwFilterFuncHeadAddr, FilterFuncAddrArray[i], (qwFilterFuncTailAddr + dwRetnCodeLen), dwVirtualFilterTailFuncAddr, pNt, dwVMEntryAddress, lpVMBlockAreaBuffer, bFileType, dwVMBlockAreaBufferRVA, pdwVMBlockCodeIndex, lpBuffer, TRUE);

	}

	//再处理Handler Function
	for (UINT i = 0; i < HandlerFuncAddrArray.size(); i++) {
		DWORD64 qwHandlerFuncHeadAddr = (DWORD64)RVAToFOA32(pNt, HandlerFuncAddrArray[i] - pNt->OptionalHeader.ImageBase) + lpBuffer;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwHandlerFuncTailAddr = 0;
		DWORD64 qwHandlerFuncCount = qwFuncTailAddr;//记录在Handler的前面而又最近的跳转地址
		for (UINT i2 = 0; i2 < JmpFuncAddressArray->size(); i2++) {
			DWORD64 qwHandlerJumpFuncAddr = (DWORD64)RVAToFOA32(pNt, (*JmpFuncAddressArray)[i2] - pNt->OptionalHeader.ImageBase) + lpBuffer;
			if (qwHandlerFuncHeadAddr > qwHandlerJumpFuncAddr) {
				continue;
			}
			else {
				if (qwHandlerFuncCount > qwHandlerJumpFuncAddr) {
					qwHandlerFuncCount = qwHandlerJumpFuncAddr;
				}
			}
		}
		qwHandlerFuncTailAddr = qwHandlerFuncCount;
		DWORD dwVirtualHandlerTailFuncAddr = HandlerFuncAddrArray[i] + (qwHandlerFuncTailAddr - qwHandlerFuncHeadAddr);
		dwSize += SingleVMOpcodePreAnalysis(qwHandlerFuncHeadAddr, HandlerFuncAddrArray[i], qwHandlerFuncTailAddr, dwVirtualHandlerTailFuncAddr, pNt, dwVMEntryAddress, lpVMBlockAreaBuffer, bFileType, dwVMBlockAreaBufferRVA, pdwVMBlockCodeIndex, lpBuffer, FALSE);

	}


	return dwSize;
}

VOID WINAPI VMOpcodeProcessor_VCSEH3(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, DWORD64 qwScopeTableAddr, std::vector<DWORD64>* JmpFuncAddressArray, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, PDWORD& pdwVMBlockCodeIndex, DWORD64 lpBuffer, std::vector<FillBackVCSeh3VMCodeInfo>* fillBackVCSeh3Array, PBYTE& lpVCSeh3VMBlockAreaBuffer) {
	//目前只能处理__try/__except,还无法处理__try/__finally
	//我们要做的就是把Filter和Handler的VM_EntryStub都换到其他地方(更换ScopeTable地址),然后常规地翻译成虚拟字节码
	//然后返回让VMOpcodeWriteEngine接着处理整个函数就可以了
	//所以你只管处理Filter和Handler就可以了
	DWORD* pdwScopeTable = (DWORD*)qwScopeTableAddr;

	std::vector<ScopeFunc> FilterFuncAddrArray;
	std::vector<ScopeFunc> HandlerFuncAddrArray;
	for (UINT i = 0, uCount = 0; i < 50; i++) { //默认检测50条DWORD
		if ((pdwScopeTable[i] >= dwVirtualFuncHeadAddr) && (pdwScopeTable[i] <= dwVirtualFuncTailAddr)) {
			ScopeFunc scopeFunc = { 0 };
			scopeFunc.dwFuncAddr = pdwScopeTable[i];
			scopeFunc.pdwScopeFuncAddr = (pdwScopeTable + i);
			uCount += 1;
			if (uCount % 2 == 0) {
				HandlerFuncAddrArray.push_back(scopeFunc);
			}
			else {
				FilterFuncAddrArray.push_back(scopeFunc);
			}

		}
	}
	//先处理Fliter Function
	for (UINT i = 0; i < FilterFuncAddrArray.size(); i++) {
		cout << "[#][VC-SEH3] Filter Head Address: 0x" << FilterFuncAddrArray[i].dwFuncAddr;
		DWORD64 qwFilterFuncHeadAddr = (DWORD64)RVAToFOA32(pNt, FilterFuncAddrArray[i].dwFuncAddr - pNt->OptionalHeader.ImageBase) + lpBuffer;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwFilterFuncTailAddr = FindFunctionTail(qwFilterFuncHeadAddr, qwFuncTailAddr, bFileType, dwRetnCodeLen);
		if (qwFilterFuncTailAddr == 0) { return; }
		// 函数大小: (qwFilterFuncTailAddr + dwRetnCodeLen) - qwFilterFuncHeadAddr
		DWORD dwVirtualFilterTailFuncAddr = FilterFuncAddrArray[i].dwFuncAddr + ((qwFilterFuncTailAddr + dwRetnCodeLen) - qwFilterFuncHeadAddr);
		SingleVMOpcodeWrite(qwFilterFuncHeadAddr, FilterFuncAddrArray[i].dwFuncAddr, (qwFilterFuncTailAddr + dwRetnCodeLen), dwVirtualFilterTailFuncAddr, pNt, dwVMEntryAddress, lpVMBlockAreaBuffer, bFileType, dwVMBlockAreaBufferRVA, pdwVMBlockCodeIndex, lpBuffer, TRUE, fillBackVCSeh3Array, FilterFuncAddrArray[i].pdwScopeFuncAddr, lpVCSeh3VMBlockAreaBuffer);



		cout << "   Filter Tail Address: 0x" << dwVirtualFilterTailFuncAddr << "     New Filter location: 0x" << *FilterFuncAddrArray[i].pdwScopeFuncAddr << endl;

	}

	//再处理Handler Function
	for (UINT i = 0; i < HandlerFuncAddrArray.size(); i++) {
		cout << "[#][VC-SEH3] Handler Head Address: 0x" << HandlerFuncAddrArray[i].dwFuncAddr;
		DWORD64 qwHandlerFuncHeadAddr = (DWORD64)RVAToFOA32(pNt, HandlerFuncAddrArray[i].dwFuncAddr - pNt->OptionalHeader.ImageBase) + lpBuffer;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwHandlerFuncTailAddr = 0;
		DWORD64 qwHandlerFuncCount = qwFuncTailAddr;//记录在Handler的前面而又最近的跳转地址
		for (UINT i2 = 0; i2 < JmpFuncAddressArray->size(); i2++) {
			DWORD64 qwHandlerJumpFuncAddr = (DWORD64)RVAToFOA32(pNt, (*JmpFuncAddressArray)[i2] - pNt->OptionalHeader.ImageBase) + lpBuffer;
			if (qwHandlerFuncHeadAddr > qwHandlerJumpFuncAddr) {
				continue;
			}
			else {
				if (qwHandlerFuncCount > qwHandlerJumpFuncAddr) {
					qwHandlerFuncCount = qwHandlerJumpFuncAddr;
				}
			}
		}
		qwHandlerFuncTailAddr = qwHandlerFuncCount;
		DWORD dwVirtualHandlerTailFuncAddr = HandlerFuncAddrArray[i].dwFuncAddr + (qwHandlerFuncTailAddr - qwHandlerFuncHeadAddr);
		SingleVMOpcodeWrite(qwHandlerFuncHeadAddr, HandlerFuncAddrArray[i].dwFuncAddr, qwHandlerFuncTailAddr, dwVirtualHandlerTailFuncAddr, pNt, dwVMEntryAddress, lpVMBlockAreaBuffer, bFileType, dwVMBlockAreaBufferRVA, pdwVMBlockCodeIndex, lpBuffer, FALSE, fillBackVCSeh3Array, HandlerFuncAddrArray[i].pdwScopeFuncAddr, lpVCSeh3VMBlockAreaBuffer);




		cout << "   Handler Tail Address: 0x" << dwVirtualHandlerTailFuncAddr << "     New Handler location: 0x" << *HandlerFuncAddrArray[i].pdwScopeFuncAddr << endl;

	}

}

VOID WINAPI SingleVMOpcodeWrite(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, PDWORD& pdwVMBlockCodeIndex, DWORD64 lpBuffer, BOOL IsFilterOrHandler, std::vector<FillBackVCSeh3VMCodeInfo>* fillBackVCSeh3Array, DWORD* pdwScopeTableFuncAddr, PBYTE& lpVCSeh3VMBlockAreaBuffer) {
	DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)
	
	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;

	conDisasm.EIP = qwFuncHeadAddr;
	conDisasm.VirtualAddr = (DWORD64)dwVirtualFuncHeadAddr;
	INT len = 0, Error = 0;

	while ((conDisasm.EIP <= qwFuncTailAddr) && (!Error)) {
		len = Disasm((LPDISASM)&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (conDisasm.EIP == qwFuncTailAddr) {
				//检查Filter还是Handler (不对Filter做处理)
				if (IsFilterOrHandler == FALSE) {//   Handler
					
					BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + *pdwVMBlockCodeIndex);
					pbvmCode += dwVMBlockCodeWriteOffset;

					*(DWORD*)(pbvmCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
					*(DWORD*)(pbvmCode + 4) = (DWORD)0x80000000; //下一字节码起始位置
					//这里的下一字节码起始位置由回调写入
					FillBackVCSeh3VMCodeInfo fillBackVcSeh3 = { 0 };
					fillBackVcSeh3.pdwFillVMCodeAddr = (DWORD*)(pbvmCode + 4);
					fillBackVcSeh3.qwTargetCheckEIP = conDisasm.EIP;
					fillBackVCSeh3Array->push_back(fillBackVcSeh3);
					*(DWORD*)(pbvmCode + 8) = FillVMOpcode(0x04, 12, VM_PUSH32);
					*(DWORD*)(pbvmCode + 12) = FillVMOpcode(0x04, 4, VMD_PUSH_IMM32);
					*(DWORD*)(pbvmCode + 16) = (DWORD)dwVMEntryAddress; //VMEntry入口地址
					*(DWORD*)(pbvmCode + 20) = FillVMOpcode(0x08, 12, VM_PUSH32);
					*(DWORD*)(pbvmCode + 24) = FillVMOpcode(0x08, 4, VMD_RETN);
					*(WORD*)(pbvmCode + 28) = (WORD)0x0000;

					dwVMBlockCodeWriteOffset += 30;

				}
				DWORD dwOriginBlockSize = qwFuncTailAddr - qwFuncHeadAddr;

				//1.清除Filter或者Handler区域的数据(数据全部设为0x90)
				memset((LPVOID)qwFuncHeadAddr, 0x90, dwOriginBlockSize);

				//2.构建VMStart引导代码并写入
				BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
				*(DWORD*)(code_VMEntryStub + 0x1) = pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + *pdwVMBlockCodeIndex; //字节码起始位置
				*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
				

				RtlCopyMemory((LPVOID)lpVCSeh3VMBlockAreaBuffer, code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
				*pdwScopeTableFuncAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)lpVCSeh3VMBlockAreaBuffer - lpBuffer)) + pNt->OptionalHeader.ImageBase;
				lpVCSeh3VMBlockAreaBuffer += sizeof(code_VMEntryStub) - 1;

				dwVMBlockCodeWriteOffset = Align(dwVMBlockCodeWriteOffset, 0x10);
				*pdwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;
				
				
				break;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}

			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}

			BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + *pdwVMBlockCodeIndex);
			pbvmCode += dwVMBlockCodeWriteOffset;
			

			DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, pbvmCode, FALSE); //指令虚拟化后的长度
			DWORD dwVMBlockCodeVirtualAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase; //字节码指针的VA
			DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, pbvmCode, dwVMBlockCodeVirtualAddr, len, lpVMBlockAreaBuffer, dwVMEntryAddress, dwVirtualFuncHeadAddr, dwVirtualFuncTailAddr, FALSE);//特殊指令所构建的代码占用的字节数(包括VMOpcode)

			DWORD dwVMUnknownOpcodeLen = 0;
			if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
				dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, pbvmCode, dwVMEntryAddress, dwVMBlockCodeVirtualAddr, len, FALSE);
			}

			dwVMBlockCodeWriteOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;

			conDisasm.EIP = conDisasm.EIP + len;
			conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
		}
		else {
			Error = 1;
		}
	}
}


DWORD WINAPI SingleVMOpcodePreAnalysis(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD* pdwVMBlockCodeIndex, DWORD64 lpBuffer, BOOL IsFilterOrHandler) {
	DWORD dwVMBlockCodeIndex = 0;//用于VMBlock Code 的索引(第1块VMBlock,第2块VMBlock...)
	DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;

	conDisasm.EIP = qwFuncHeadAddr;
	conDisasm.VirtualAddr = (DWORD64)dwVirtualFuncHeadAddr;
	INT len = 0, Error = 0;

	while ((conDisasm.EIP <= qwFuncTailAddr) && (!Error)) {
		len = Disasm((LPDISASM)&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (conDisasm.EIP == qwFuncTailAddr) {
				//检查Filter还是Handler (不对Filter做处理)
				if (IsFilterOrHandler == FALSE) {//   Handler
					dwVMBlockCodeWriteOffset += 30;
				}

				dwVMBlockCodeWriteOffset = Align(dwVMBlockCodeWriteOffset, 0x10);
				dwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;


				break;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}

			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}

			BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + dwVMBlockCodeIndex);
			pbvmCode += dwVMBlockCodeWriteOffset;


			DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, NULL, TRUE);//指令虚拟化后的长度
			DWORD dwVMBlockCodeVirtualAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase; //字节码指针的VA
			DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, NULL, NULL, len, NULL, NULL, dwVirtualFuncHeadAddr, dwVirtualFuncTailAddr, TRUE);//特殊指令所构建的代码占用的字节数


			DWORD dwVMUnknownOpcodeLen = 0;
			if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
				dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, NULL, NULL, NULL, len, TRUE);
			}

			dwVMBlockCodeWriteOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;

			conDisasm.EIP = conDisasm.EIP + len;
			conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
		}
		else {
			Error = 1;
		}
	}
	return dwVMBlockCodeIndex;
}