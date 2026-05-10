#pragma once
#include "MegSerialPort00Bsc.h"
class  AFX_EXT_CLASS  CMegSerialPort01Info : public CMegSerialPort00open {
public:
	CMegSerialPort01Info();
	~CMegSerialPort01Info();

	//methods


	//data
public:
	int getEvtMask(DWORD *pdwEvtMask = NULL);
	int getModemStat(DWORD *pdwMdmStat = NULL);
	int getComStat(COMSTAT *pComStat = NULL, DWORD *pdwErr = NULL);
	int getCommProperties(COMMPROP *pCommprop = NULL);
	int getComTimeOut(COMMTIMEOUTS *pComTO = NULL);
	int getSPbuff(DWORD &buffIn, DWORD &buffOut);
	DCB*  getDcb(DCB* pDcb);
	int  setDcb(DCB* pDcb);

	int traceDCB();
	int traceComStat();
	int traceModemStat();
	int traceComEvtWait();
	int traceComEvtMask();
	int traceComErr();

	int getErrorStatus(void);
	CString getComPortName(void);

	int checkSetableParams(BOOL bShowInfo);
	DWORD getMaxBaud();
	WORD getSetableDataBits();
	int getInternalBufSz(DWORD& dwIn, DWORD& dwOut);
	int getStopbits(WORD& dwStopBits, float& fBits);
	int getParityBits(WORD& dwParityBits);
};

