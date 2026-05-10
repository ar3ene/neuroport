#pragma once
#include "digittrackadc.h"

class   AFX_EXT_CLASS CDigitTrackADC1PortCtl :
	public CDigitTrackADC
{
public:
	CDigitTrackADC1PortCtl(void);
	~CDigitTrackADC1PortCtl(void);

public:
	int _01SerialPortCloseClean();
	int _02SerialPortOpenInit();
	int _03SerialPortSetting();
	int _04serialPortStopReading();
	int _06SerialPortReadyForRead(void);
	int _07isReady4digit(void);
	int _08SerialPortCloseCleanReset();

	int _09serialPortStartReading(int bStylusDrive);
};
