// SerialPortWritexj1OL.h: interface for the CSerialPortWritexj1OL class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTWRITEXJ1OL_H__13B797F8_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTWRITEXJ1OL_H__13B797F8_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortWritexj.h"

class  AFX_EXT_CLASS CSerialPortWritexj1OL : public CSerialPortWritexj  
{
public:
	CSerialPortWritexj1OL();
	virtual ~CSerialPortWritexj1OL();

public:
	int flushSPbuff();
	int sendCommand2SP(CString command);
	int write2serialPort(CString  data);
	int waitWriteR2End();
	int startWaitOWriteEvt();
	int waitOWriteEvt();

protected:
	int initOWriteEvt();

};

#endif // !defined(AFX_SERIALPORTWRITEXJ1OL_H__13B797F8_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
