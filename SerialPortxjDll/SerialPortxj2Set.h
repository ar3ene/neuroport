// SerialPortxj2Set.h: interface for the CSerialPortxj2Set class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ2SET_H__13B797E2_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ2SET_H__13B797E2_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj1Info.h"

class  AFX_EXT_CLASS CSerialPortxj2Set : public CSerialPortxj1Info  
{
public:
	CSerialPortxj2Set();
	virtual ~CSerialPortxj2Set();

public:
	int setSPEvtMask(DWORD dwEvt = EV_BREAK | EV_CTS | EV_DSR | EV_ERR | EV_RING | EV_RLSD|EV_RXCHAR | EV_RXFLAG|EV_TXEMPTY);
	int setSPComTimeOuts(COMMTIMEOUTS *pTimeOut=NULL);
	int setSPBuff(DWORD dwInQueue = 0, DWORD dwOutQueue = 0);
	int setDCB(DCB *pDcb=NULL);
	int setComParmDefault();

public:
	int setHardwareHandshaking(bool bRtsCts);
	int setEvtMaskDefault(void);
};

#endif // !defined(AFX_SERIALPORTXJ2SET_H__13B797E2_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
