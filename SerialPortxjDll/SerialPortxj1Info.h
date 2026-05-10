// SerialPortxj1Info.h: interface for the CSerialPortxj1Info class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALPORTXJ1INFO_H__13B797E1_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SERIALPORTXJ1INFO_H__13B797E1_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SerialPortxj.h"

class  AFX_EXT_CLASS CSerialPortxj1Info : public CSerialPortxj  
{
public:
	CSerialPortxj1Info();
	virtual ~CSerialPortxj1Info();

//methods
public:
	int getDCB(DCB *pDCB=NULL);
	int getCurrentAllSpInfo();


//data
public:
	int getEvtMask(DWORD *pdwEvtMask=NULL);
	int getModemStat(DWORD *pdwMdmStat=NULL);
	int getComStat(COMSTAT *pComStat=NULL, DWORD *pdwErr=NULL);
	int getCommProperties(COMMPROP *pCommprop=NULL);
	int getComTimeOut(COMMTIMEOUTS *pComTO = NULL);
	int getSPbuff(DWORD &buffIn, DWORD &buffOut);
	int traceCurrentAllSPInfo();
	int traceDCB();
	int traceComStat();
	int traceModemStat();
	int traceComEvtWait();
	int traceComEvtMask();
	int traceComErr();

	int getErrorStatus(void);
	CString getComPortName(void);
	int getCurrentSPNameID(void);

	CString getSelectPortName(int nSelect);
};

#endif // !defined(AFX_SERIALPORTXJ1INFO_H__13B797E1_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
