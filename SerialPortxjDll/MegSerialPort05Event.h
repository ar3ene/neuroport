#pragma once
#include "MegSerialPort07WritOL.h"

class   AFX_EXT_CLASS CMegSerialPort07Xevent : public CMegSerialPort07WritOL {
public:
	CMegSerialPort07Xevent();
	~CMegSerialPort07Xevent();
private:
	friend UINT functCheckMePortEvt(LPVOID pPE);
public:
	int waitCommEvtX(DWORD *pdwEvt = NULL);
	int waitCommEvtHandleSignal(DWORD dwEvtWaitTime = 10);

public:
	int monitPortEvtEnd();
	int monitPortEvtBegin();
	int checkPortEvt();

	//friend UINT functCheckMePortEvt(LPVOID pPE);

	int closeDeleteOlEvt();
};

