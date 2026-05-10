// SerialPortReadWriteSetxj1Trig.cpp: implementation of the CSerialPortReadWriteSetxj1Trig class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortReadWriteSetxj1Trig.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortReadWriteSetxj1Trig::CSerialPortReadWriteSetxj1Trig()
{

}

CSerialPortReadWriteSetxj1Trig::~CSerialPortReadWriteSetxj1Trig()
{

}

int CSerialPortReadWriteSetxj1Trig::sendTrigger(CString &trig)
{
	if(!this->m_serialPortWritexj1OL.sendCommand2SP(trig)){
		TRACE(_T("Send trigger failed \n"));
		return false;
	}
	return true;
}

int CSerialPortReadWriteSetxj1Trig::testTrigger(CString &trg, int trial, BOOL log)
{
	if(trial <= 0)  trial = 10; //default 10 time;

	CSerialLogxj stiLog;
	stiLog.setFileName(_T("TriggerTest.txt"));
	stiLog.recordDate();

	int i=0;
	for(i =0; i < trial; i++){

		if(!this->m_serialPortWritexj1OL.sendCommand2SP(trg)){
			return false;
		}

		this->flushSPbuff();

		if(log){
			stiLog.addTime(::timeGetTime());
			stiLog.addInfo(trg);
		}

	}
	stiLog.saveLog();
	CString result;
	result.Format(_T("Test trigger :%d  error:%d"), trial, trial-i);
	::AfxMessageBox(result);

	return true;
}

int CSerialPortReadWriteSetxj1Trig::testTrigger(CString &trg)
{
	for(int i =0; i < 10; i++){
		if(!this->m_serialPortWritexj1OL.sendCommand2SP(trg)){
			::AfxMessageBox(_T("Error in open serial port"));
			return false;
		}
		this->flushSPbuff();
		//TRACE(_T("time:%d\n"), ::timeGetTime());
	}

	return true;
}
