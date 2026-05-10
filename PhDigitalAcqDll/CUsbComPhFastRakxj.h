#pragma once
#include "CUsbComPhFastRak06PortCtl.h"

class   AFX_EXT_CLASS   CUsbComPhFastRakxj : public CUsbComPhFastRak06PortCtl
{
public:
	CUsbComPhFastRakxj();
	virtual ~CUsbComPhFastRakxj();
private:
	int set4ClickRead();
	int set4StylusSend(CDialog* pDlgParent);
 	int set4ContinueReceive(CDialog* pDlgParent);

public:
	int onOneRead();
	int OnToggleContinuousRead();
	int onToggleStylusSend();
	int onToggleCapture();
	int onGetLastData();
};


