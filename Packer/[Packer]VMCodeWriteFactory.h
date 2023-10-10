#ifndef _LVMPROTECT_PACKER_VMCODEWRITE_FACTORY
#define _LVMPROTECT_PACKER_VMCODEWRITE_FACTORY

#include <Windows.h>
#include "[Packer]VMCodeWrite.h"

class VMCodeWriteFactory {
private:

	// 虚拟字节码写入区域指针
	BYTE* m_pbVMBlockCode;

	// 写入的虚拟字节码的总长度
	DWORD m_dwVMCodeLen;

	// 是否只记录长度不写入虚拟字节码
	BOOL m_bOnlyRetuenLen;

	// 从进入写入状态开始，此前总共压入VM栈的总字节数（针对异常域 VMStackBackTrackBytes）
	BYTE m_bExceptionPushBytes;
	
	// 从进入写入状态开始，此前写入虚拟字节码的字节数（针对异常域 VMEIPBackTrackBytes）
	BYTE m_bExceptionWriteBytes;



public:

	// 进入虚拟字节码写入状态
	VOID WriteBegin(BYTE* pbVMBlockCode, BOOL bOnlyRetuenLen);
	
	//向VM栈中压入内存数据
	VOID vdPushMem(OPTYPE* pOpType);

	//向VM栈中压入寄存器数据
	VOID vdPushReg(OPTYPE* pOpType); //通过参数来将数据传输到VM栈中

	//向VM栈中压入立即数数据
	VOID vdPushImm(DWORD dwImmValue,Int32 Opsize); //第二个参数 [opSize] 仅仅指明实际需要压入VM栈的大小
	
	//从VM栈中弹出数据到寄存器
	VOID vdPopReg(OPTYPE* pOpType);

	//从VM栈中弹出数据到内存
	VOID vdPopMem(OPTYPE* pOpType);

	//从VM栈中释放第一个数据
	VOID vdFree();

	//写入VMBlock执行终止的虚拟字节码
	VOID vdRetn(WORD wdReleaseBytes);

	// 构建VMCODE
	VOID BuildVMOpcode(BYTE bStackBackTrackBytes, WORD wdVMOpcode);

	// 结束虚拟字节码写入状态，并返回写入的虚拟化指令的长度
	DWORD WriteEnd();

};

#endif