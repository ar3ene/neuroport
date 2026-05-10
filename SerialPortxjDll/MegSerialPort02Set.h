#pragma once
#include "MegSerialPort01Info.h"
class   AFX_EXT_CLASS CMegSerialPort02Set : public CMegSerialPort01Info {
public:
	CMegSerialPort02Set();
	~CMegSerialPort02Set();
public:
	int setSPEvtMask(DWORD dwEvt = EV_BREAK | EV_CTS | EV_DSR | EV_ERR | EV_RING | EV_RLSD | EV_RXCHAR | EV_RXFLAG | EV_TXEMPTY);
	
	int setSPComTimeOuts(COMMTIMEOUTS *pTimeOut = NULL);
	int setTimeOuts();
	int setTimeOuts2MiniDelay();

	int setSPBuff(DWORD dwInQueue = 0, DWORD dwOutQueue = 0);
	
	DCB * getDCB(DCB *pDCB = NULL);
 	int setDCB(DCB *pDcb = NULL);
	int setComParmDefault();

	int isComBaudReteSetable(BOOL bShowInfo);
	int setBaudSpeed(DWORD nBaud);
	int setParity(BYTE nParity);
	int setStopBits(BYTE nStopBits);
	int setByteSize(BYTE nByteSize);

	int setHardwareHandshaking(bool bRtsCts);
	int setEvtMaskDefault(void);

	int dataTerminalReadClear(); //DTR clear
	int dataTerminalReadSet();	 //set DTR

	int setFlowControl(int nType); //RTS clear
	int requestToSendClear(); //RTS clear
	int requestToSendSet();   //RTS set

	int setXOFFreceived();
	int setXONreceived();


	int setBreak2suspendTransms();
	int clearBreak2RestoreTransms();


	int resetDevice();
	int configure(DWORD nBaudRate, WORD nParity, WORD nByteSz, WORD nStopSz);
};

