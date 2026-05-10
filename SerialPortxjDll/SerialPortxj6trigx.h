
#pragma once

#include "SerialPortxj6TrigFile.h"

class AFX_EXT_CLASS CSerialPortxj6trigx : public CSerialPortxj6TrigFile
{
public:
	CSerialPortxj6trigx();
	virtual ~CSerialPortxj6trigx();
protected:
	UINT m_uTrigWay;

public:
	int getTriggerNumberX(const int nWait=0);
	int getTriggerNumber(const int nWait=0);
	int readTriggerNumber(const int nWait=0);
	int sendTrig2SPP(int i=-1);
	int testTrig2Pin();
	int showSpTrigDiag();
	int openTrigSerialPortPro();

};
