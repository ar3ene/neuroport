#pragma once
#include "AdcPhCom.h"

class   AFX_EXT_CLASS CAdcPhCom1PortCtl :
	public CAdcPhCom
{
public:
	CAdcPhCom1PortCtl(void);
	~CAdcPhCom1PortCtl(void);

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
