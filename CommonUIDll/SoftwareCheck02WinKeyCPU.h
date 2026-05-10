#pragma once
#include "SoftwareCheck.h"

class AFX_EXT_CLASS CSoftwareCheck02WinKeyCPU : public CSoftwareCheck
{
public:
	CSoftwareCheck02WinKeyCPU();
	~CSoftwareCheck02WinKeyCPU();
private:
	CString encodeWinKey();
	int decodeWinKey(CString sActCode);

public:
	CString getWindowKey();

public:
	CString getCpuPrdCode2LockString();	//CPU + lock
	CString getActCpuKey4CpuPrdCode(CString sCpuPrdCode);
	int  checkActCpuKeyString2CPU_ID(CString sActCpu, BOOL bSilent);

};

