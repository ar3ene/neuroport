#pragma once
#include "DigTrkCommandHandl1NDI01.h"

class   AFX_EXT_CLASS CDigTrkCommandHandl2Polhemus :
	public CDigTrkCommandHandl1NDI01
{
public:
	CDigTrkCommandHandl2Polhemus(void);
	~CDigTrkCommandHandl2Polhemus(void);

protected:
	int resetPolhemusSystem(void);
	int checkPolhemusRawASIIData(CString strRx);
	int _b01interpretPolhemusData(CString& strRX, CLxyzRxyz& fData, CPhRxxFloatSet& rxxFloatSet);
	int readPohemusTrackerPosition(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);
};
