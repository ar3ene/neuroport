
#pragma once

#include "SerialPortxj5Read.h"
#define TRIG_TIME 10
#define TRIG_SP_PIN 0
#define TRIG_SP_PULSE 1
#define TRIG_SP_DATA 2
#define TRIG_SP_NUMB 3

class AFX_EXT_CLASS CSerialPortxj5trigger : public CSerialPortxj5PortEvents  
{
public:
	CSerialPortxj5trigger();
	virtual ~CSerialPortxj5trigger();
private:
	int sendByte2SPPin(int i=-1);

public:
	int initTrigSerialStdReceive();
	int initTrigSerialStdSend();
	int writeTriggerNumber(int i=1);
	int sendPulse2SP(int i = 0);
	int sendString2SP(CString trig);
	int testTrig2Pin();
	int initTriggeringDBC();
	DWORD getTrigSendTime() const;
	int setTrigSendTime(DWORD dwTST);
	CString getLastDDXJInfo() const;
	int openTrigSerialPortStd();

protected:
	UINT m_uTrigger;
	WORD m_wSPortAddress;
	DWORD m_dwTrigSendTime;
	BOOL m_bWaitSendTrigNumber;
	friend class CDlgSpTrigDiagnosis;

protected:
	//int serialize(CArchive &ar);
	int waitTrig2SendEnd();
	int initTrigEvt();

private:
//	friend class CDlgSpTrigDiagnosis;
};
 