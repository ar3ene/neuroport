// SerialPortxj5Write1OL.h: interface for the CSerialPortxj5Write1OL class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ5WRITE1OL_H__13B797F3_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ5WRITE1OL_H__13B797F3_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj5Write.h"

class CSerialPortxj5Write1OL : public CSerialPortxj5Write  
{
public:
	CSerialPortxj5Write1OL();
	virtual ~CSerialPortxj5Write1OL();

//methods
public:

//data member
public:
	int checkWriteComEvt();
	int waitWriteEvtMask();
	int initWrite();
	int writeCommand(CString commander);
	int writeBufferN();
	int openComWriteOL(CString p_comName="COM2");

protected:
	int writeBuffNWaitEnd();
	int waitWriteResult2End();
	int initWritEvt();
	int getWriteResult2End();

};

#endif // !defined(AFX_SERIALPORTXJ5WRITE1OL_H__13B797F3_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
