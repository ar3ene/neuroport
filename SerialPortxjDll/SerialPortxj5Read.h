// SerialPortxj5Read.h: interface for the CSerialPortxj5PortEvents class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ5READ_H__13B797E9_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ5READ_H__13B797E9_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj4Default.h"

class  AFX_EXT_CLASS CSerialPortxj5PortEvents : public CSerialPortxj4Write  
{
public:
	CSerialPortxj5PortEvents();
	virtual ~CSerialPortxj5PortEvents();

public:
	int monitPortEvtEnd();
	int monitPortEvtBegin();
	int checkPortEvt();

	friend UINT functCheckPortEvt(LPVOID pPE);

protected:
	int waitCommEvtX(DWORD *pdwEvt=NULL);
	int waitCommEvtHandleSignal(DWORD dwEvtWaitTime=10);

//data
public:	

protected:


};

#endif // !defined(AFX_SERIALPORTXJ5READ_H__13B797E9_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
