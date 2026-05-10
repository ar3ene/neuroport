// SerialPortxj5Read1OL.h: interface for the CSerialPortxj6ReadOL class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ5READ1OL_H__13B797F5_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ5READ1OL_H__13B797F5_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj5Read.h"

class  AFX_EXT_CLASS CSerialPortxj6ReadOL : public CSerialPortxj5PortEvents  
{
public:
	CSerialPortxj6ReadOL();
	virtual ~CSerialPortxj6ReadOL();

public:
	//int _b02CloseReadHandle(void);
	//HANDLE initReadOLEvt(bool bNew);
	int stopCurrentReading();
	int readSerialPortDefault();
	int waitComCharOL();

protected:
	int waitReadOLTimedR(DWORD dwWaitT, DWORD &dwReaded);
	int waitReadOLTimedR();
	int waitReadOL2EndR();
	int getReadOLTimedR();
	int getReadOL2EndR();
	int getReadOLInfo2End();
	int getReadOLInfo();
	int checkReadLoop();

};

#endif // !defined(AFX_SERIALPORTXJ5READ1OL_H__13B797F5_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
