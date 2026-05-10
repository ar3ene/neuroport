// SerialPortReadWriteSetxj1Trig.h: interface for the CSerialPortReadWriteSetxj1Trig class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTREADWRITESETXJ1TRIG_H__C6E07FE0_EEB1_11D3_9702_9C94CA826216__INCLUDED_)
#define AFX_SERIALPORTREADWRITESETXJ1TRIG_H__C6E07FE0_EEB1_11D3_9702_9C94CA826216__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <mmsystem.h> //by jing
#include "SerialPortReadWriteSetxj.h"
#include "SerialLogxj.h" //by jing

class AFX_EXT_CLASS CSerialPortReadWriteSetxj1Trig : public CSerialPortReadWriteSetxj  
{
public:
	CSerialPortReadWriteSetxj1Trig();
	virtual ~CSerialPortReadWriteSetxj1Trig();

public:
	int testTrigger(CString &trg);
	int testTrigger(CString &trg, int trial, BOOL log);
	int sendTrigger(CString &trig);

};

#endif // !defined(AFX_SERIALPORTREADWRITESETXJ1TRIG_H__C6E07FE0_EEB1_11D3_9702_9C94CA826216__INCLUDED_)
