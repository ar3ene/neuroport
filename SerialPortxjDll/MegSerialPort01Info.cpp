#include "stdafx.h"
#include "MegSerialPort01Info.h"
#include "DlgCommPropt.h" //by jing

CMegSerialPort01Info::CMegSerialPort01Info()
{
}


CMegSerialPort01Info::~CMegSerialPort01Info()
{
}

int CMegSerialPort01Info::traceComErr()
{
	//get the current information;
	//the getComStat also get the com err;
	if (!this->getComStat()) return false;
	//Trace
	TRACE(_T("\n in traceComErr() \n"));


	if ((m_dwComErr & CE_BREAK) == CE_BREAK)
		TRACE(_T("The hardware detected a break condition\n"));
	if (CE_DNS == (m_dwComErr & CE_DNS))
		TRACE(_T("A parallel device is not selected \n"));
	if (CE_FRAME == (m_dwComErr & CE_FRAME))
		TRACE(_T("The hardware detected a framing error.\n"));
	if (CE_IOE == (m_dwComErr & CE_IOE))
		TRACE(_T("An I/O error occurred during communications with the device \n"));
	if (CE_MODE == (m_dwComErr & CE_MODE))
		TRACE(_T("The requested mode is not supported, or the hFile parameter is invalid. If this value is specified, it is the only valid error\n"));
	if (CE_OOP == (m_dwComErr & CE_OOP))
		TRACE(_T("A parallel device signaled that it is out of paper.\n"));
	if (CE_OVERRUN == (m_dwComErr & CE_OVERRUN))
		TRACE(_T("A character-buffer overrun has occurred. The next character is lost.\n"));
	if (CE_PTO == (m_dwComErr & CE_PTO))
		TRACE(_T("A time-out occurred on a parallel device.\n"));
	if (CE_RXOVER == (m_dwComErr & CE_RXOVER))
		TRACE(_T("An input buffer overflow has occurred. There is either no room in the input buffer, or a character was received after the end-of-file (EOF) character.\n"));
	if (CE_RXPARITY == (m_dwComErr & CE_RXPARITY))
		TRACE(_T("The hardware detected a parity error.\n"));
	if (CE_TXFULL == (m_dwComErr & CE_TXFULL))
		TRACE(_T("The application tried to transmit a character, but the output buffer was full."));
	return true;
}

int CMegSerialPort01Info::traceComEvtMask()
{
	//get the current information;
	if (!this->getEvtMask()) return false;

	////trace 
	//TRACE(_T("\n in traceComEvtMask() \n"));

	//if(m_dwEvtMask & EV_RXCHAR){
	//	TRACE(_T("EV_RXCHAR A character was received and placed in the input buffer. \n"));
	//}

	//if(m_dwEvtMask & EV_BREAK){
	//	TRACE(_T("V_BREAK A break was detected on input\n"));
	//}
	//if(m_dwEvtMask & EV_CTS){
	//	TRACE(_T("EV_CTS The CTS (clear-to-send) signal changed state\n"));
	//}
	//if(m_dwEvtMask & EV_DSR){
	//	TRACE(_T("EV_DSR The DSR (data-set-ready) signal changed state. \n"));
	//}
	//if(m_dwEvtMask &EV_ERR){
	//	TRACE(_T("EV_ERR A line-status error occurred. Line-status errors are CE_FRAME, CE_OVERRUN, and CE_RXPARITY.\n"));
	//}
	//if(EV_EVENT1 & m_dwEvtMask){
	//	TRACE(_T("EV_EVENT1 An event of the first provider-specific type occured. \n"));
	//}
	//if(m_dwEvtMask & EV_EVENT2){
	//	TRACE(_T("EV_EVENT2 An event of the second provider-specific type occured. \n"));
	//}
	//if(m_dwEvtMask & EV_PERR){
	//	TRACE(_T("EV_PERR A printer error occured. \n"));
	//}
	//if(m_dwEvtMask & EV_RING){
	//	TRACE(_T("EV_RING A ring indicator was detected. \n"));
	//}
	//if(m_dwEvtMask & EV_RLSD){
	//	TRACE(_T("EV_RLSD The RLSD (receive-line-signal-detect) signal changed state.\n"));
	//}
	//if(m_dwEvtMask & EV_RX80FULL){
	//	TRACE(_T("EV_RX80FULL The receive buffer is 80 percent full. \n"));
	//}
	//if(m_dwEvtMask & EV_RXFLAG){
	//	TRACE(_T("EV_RXFLAG The event character was received and placed in\n"),
	//		"the input buffer. The event character is specified in the device's DCB structure\n, _T(" ,
	//		"which is applied to a serial port by using the SetCommState function. \n"));
	//}
	//if(m_dwEvtMask & EV_TXEMPTY){
	//	TRACE(_T("EV_TXEMPTY The last character in the output buffer was sent. \n"));
	//}

	return true;
}

int CMegSerialPort01Info::traceComEvtWait()
{
	//TRACE(_T("\n in traceComEvtWait() \n"));

	////just for use trace the return from wait funcion;
	//CString tempEW;
	//if(m_dwEvtWait & EV_RXCHAR){
	//	tempEW.Format(_T("%s\n"), _T("EV_RXCHAR A character was received and placed in the input buffer."));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}

	//if(m_dwEvtWait & EV_BREAK){
	//	tempEW.Format(_T("%s"), _T("V_BREAK A break was detected on input\n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_CTS){
	//	tempEW.Format(_T("%s"), _T("EV_CTS The CTS (clear-to-send) signal changed state\n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_DSR){
	//	tempEW.Format(_T("%s"), _T("EV_DSR The DSR (data-set-ready) signal changed state. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait &EV_ERR){
	//	tempEW.Format(_T("%s"), _T("EV_ERR A line-status error occurred. Line-status errors are CE_FRAME, CE_OVERRUN, and CE_RXPARITY.\n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(EV_EVENT1 & m_dwEvtWait){
	//	tempEW.Format(_T("%s"), _T("EV_EVENT1 An event of the first provider-specific type occured. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_EVENT2){
	//	tempEW.Format(_T("%s"), _T("EV_EVENT2 An event of the second provider-specific type occured. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_PERR){
	//	tempEW.Format(_T("%s"), _T("EV_PERR A printer error occured. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_RING){
	//	tempEW.Format(_T("%s"), _T("EV_RING A ring indicator was detected. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_RLSD){
	//	tempEW.Format(_T("%s"), _T("EV_RLSD The RLSD (receive-line-signal-detect) signal changed state.\n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_RX80FULL){
	//	tempEW.Format(_T("%s"), _T("EV_RX80FULL The receive buffer is 80 percent full. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_RXFLAG){
	//	tempEW.Format(_T("%s"), _T("EV_RXFLAG The event character was received and placed in\n"),
	//		"the input buffer. The event character is specified in the device's DCB structure\n, _T(" ,
	//		"which is applied to a serial port by using the SetCommState function. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	//if(m_dwEvtWait & EV_TXEMPTY){
	//	tempEW.Format(_T("%s"), _T("EV_TXEMPTY The last character in the output buffer was sent. \n"));
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//}
	return true;
}

int CMegSerialPort01Info::traceModemStat()
{
	TRACE(_T("\n in traceModemStat() \n"));

	//update the new information;
	if (!this->getModemStat()) return false;
	//trace;
	if (MS_CTS_ON == (MS_CTS_ON & this->m_dwModemStat)) {
		TRACE(_T("The CTS  (clear-to-send) signal is on \n"));
	}
	if (MS_DSR_ON == (MS_DSR_ON & this->m_dwModemStat)) {
		TRACE(_T("The DSR (data-set-ready) signal is on \n"));
	}
	if (MS_RING_ON == (MS_RING_ON & this->m_dwModemStat)) {
		TRACE(_T("The ring indicator signal is on. \n"));
	}
	if (MS_RLSD_ON == (MS_RLSD_ON & this->m_dwModemStat)) {
		TRACE(_T("The RLSD (receive-line-signal-detect) signal is on. \n"));
	}
	return true;
}

int CMegSerialPort01Info::traceComStat()
{
	TRACE(_T(" \n in traceComStat() \n"));

	//get new com state information;
	if (!this->getComStat()) return false;

	//trace;
	if (this->m_comStat.fCtsHold)
		TRACE(_T("waiting for the CTS (clear-to-send) signal to be sent\n"));
	if (this->m_comStat.fDsrHold)
		TRACE(_T("waiting for the DSR (data-set-ready) signal to be sent\n"));
	if (this->m_comStat.fRlsdHold)
		TRACE(_T("waiting for the RLSD (receive-line-signal-detect) signal to be sent\n"));
	if (this->m_comStat.fXoffHold)
		TRACE(_T("waiting because the XOFF character was received \n"));
	if (this->m_comStat.fXoffSent)
		TRACE(_T("waiting because the XOFF character was transmitted\n"));
	if (this->m_comStat.fEof)
		TRACE(_T("end-of-file (EOF) character has been received\n"));
	if (this->m_comStat.fTxim)
		TRACE(_T("There is a character queued for transmission that has come to the communications device \n"));

	TRACE(_T("%d bytes received but not read by a ReadFile operation \n"), this->m_comStat.cbInQue);
	TRACE(_T("%d bytes remaining to be transmitted for all overlapped write operation \n"), this->m_comStat.cbOutQue);
	return true;
}

int CMegSerialPort01Info::traceDCB()
{
	TRACE(_T(" \n in traceDCB() \n"));
	//update new information;
	//if (!this->getDCB()) return false;
	ZeroMemory(&this->m_dcb, sizeof(DCB));
	this->m_dcb.DCBlength = sizeof(DCB);//DCB  device-control block;
	if (m_hCom) {
		::GetCommState(m_hCom, &m_dcb);
	}
	 
	//
	TRACE(_T("DCB Size:dcb.DCBlength %d \n"), this->m_dcb.DCBlength);
	TRACE(_T("dcb.BaudRate:%d \n"), this->m_dcb.BaudRate);
	if (this->m_dcb.fBinary)
		TRACE(_T("binary mode is enabled\n"));
	else
		TRACE(_T("non-binary mode: Win32 API does not support nonbinary \n"));

	TRACE(_T("parity checking is :%d \n"), this->m_dcb.fParity);
	TRACE(_T("CTS (clear-to-send) signal is monitored for output flow control.%d  \n"), this->m_dcb.fOutxCtsFlow);
	TRACE(_T("DSR (data-set-ready) signal is monitored for output flow control:%d \n"), this->m_dcb.fOutxDsrFlow);
	if (this->m_dcb.fDtrControl & DTR_CONTROL_DISABLE)
		TRACE(_T("Disables the DTR line when the device is opened and leaves it disabled\n"));
	if (this->m_dcb.fDtrControl & DTR_CONTROL_ENABLE)
		TRACE(_T("Enables the DTR line when the device is opened and leaves it on.\n"));
	if (this->m_dcb.fDtrControl &  DTR_CONTROL_HANDSHAKE)
		TRACE(_T("Enables DTR handshaking. If handshaking is enabled, it is an error for the application to adjust the line by using the EscapeCommFunction function\n"));

	TRACE(_T("fDsrSensitivity TRUE, the driver ignores any bytes received, unless the DSR modem input line is high:%d\n"), this->m_dcb.fDsrSensitivity);
	TRACE(_T("Specifies whether transmission stops when the input buffer is full and the driver has transmitted the XoffChar character:%d \n"), this->m_dcb.fTXContinueOnXoff);

	TRACE(_T("Specifies whether XON/XOFF flow control is used during transmission:%d \n"), this->m_dcb.fOutX);
	TRACE(_T("Specifies whether XON/XOFF flow control is used during reception:%d \n"), this->m_dcb.fInX);
	TRACE(_T("Specifies whether bytes received with parity errors are replaced with the character specified by the ErrorChar member:%d \n"), this->m_dcb.fErrorChar);
	TRACE(_T("Specifies whether null bytes are discarded:%d \n"), this->m_dcb.fNull);
	TRACE(_T("Specifies the RTS (request-to-send) flow control:%d \n"), this->m_dcb.fRtsControl);
	TRACE(_T("Specifies whether read and write operations are terminated if an error occurs:%d \n"), this->m_dcb.fAbortOnError);
	TRACE(_T("fDummy2 Reserved:%d \n"), this->m_dcb.fDummy2);
	TRACE(_T("wReserved Not used; must be set to zero:%d \n"), this->m_dcb.wReserved1);//.wReserved);
	TRACE(_T("Specifies the minimum number of bytes allowed in the input buffer before the XON character is sent:%d \n"), this->m_dcb.XonLim);
	TRACE(_T("xOffLim Specifies the maximum number of bytes allowed in the input buffer before the XOFF character is sent:%d \n"), this->m_dcb.XoffLim);
	TRACE(_T("Specifies the number of bits in the bytes transmitted and received:%d \n"), this->m_dcb.ByteSize);
	TRACE(_T("Specifies the parity scheme to be used. This member can be one of the following values:%d \n"), this->m_dcb.fParity);
	TRACE(_T("StopBits :%d\n"), this->m_dcb.StopBits);
	TRACE(_T("XonChar :%d \n"), this->m_dcb.XonChar);
	TRACE(_T("XoffChar :%d \n"), this->m_dcb.XoffChar);
	TRACE(_T("ErrorChar :%d \n"), this->m_dcb.ErrorChar);
	TRACE(_T("EofChar :%d \n "), this->m_dcb.EofChar);
	TRACE(_T("EvtChar :%d \n "), this->m_dcb.EvtChar);
	TRACE(_T("wReserved1 :%d \n "), this->m_dcb.wReserved1);
	return true;
}

DCB*  CMegSerialPort01Info::getDcb(DCB* pDcb)
{
	if(!isOpen()) return false;

	ZeroMemory(&this->m_dcb, sizeof(DCB));
	this->m_dcb.DCBlength = sizeof(DCB);//DCB  device-control block;
	if (m_hCom) {
		if (!GetCommState(m_hCom, &m_dcb)) {
			TRACE("Get CommState:%d \n", GetLastError());
		}
	}
	if (pDcb) {
		(*pDcb) = m_dcb;
	}

	return &m_dcb;
}

int CMegSerialPort01Info::setDcb(DCB* pDcb)
{
	if (!isOpen()) return false;
	if (!pDcb) return false;


	if (!SetCommState(m_hCom, pDcb)) {     // set new state
		TRACE("SetCommState failed:%d ", GetLastError());
		return false;
	}
 
	return false;
}

int CMegSerialPort01Info::getSPbuff(DWORD &buffIn, DWORD &buffOut)
{
	if (!this->isOpen()) {
		return false;
	}
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	this->m_commProp.wPacketLength = sizeof(this->m_commProp);

	if (::GetCommProperties(this->m_hCom, &this->m_commProp)) {
		this->m_dwReadBuff = this->m_commProp.dwCurrentRxQueue;
		this->m_dwWriteBuff = this->m_commProp.dwCurrentTxQueue;
	} else {
		CString s;
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}

	buffIn = this->m_dwReadBuff;
	buffOut = this->m_dwWriteBuff;

	return true;
}

int CMegSerialPort01Info::getComTimeOut(COMMTIMEOUTS *pComTO)
{
	if (this->m_hCom == INVALID_HANDLE_VALUE) return false;

	BOOL cto = ::GetCommTimeouts(m_hCom, &this->m_comTimeOuts);
	if (!cto) {
		CString temp;
		temp.Format(_T("get comm time out err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	}

	//pass to;
	if (pComTO) {
		*pComTO = this->m_comTimeOuts;
	}

	return true;

}

int CMegSerialPort01Info::getCommProperties(COMMPROP *pCommprop)
{

	if (this->m_hCom == INVALID_HANDLE_VALUE) {
		ASSERT(false);
		return false;
	}

	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	this->m_commProp.wPacketLength = sizeof(this->m_commProp);

	if (::GetCommProperties(this->m_hCom, &this->m_commProp)) {
		if (pCommprop) {
			*pCommprop = this->m_commProp;
		} else {

			CDlgCommPropt cp;
			cp.m_commProp = this->m_commProp;

			if (IDOK == cp.DoModal()) {

			}
		}
	} else {
		CString s;
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}

	return true;
}

int CMegSerialPort01Info::getComStat(COMSTAT *pComStat, DWORD *pdwErr)
{
	if (INVALID_HANDLE_VALUE == m_hCom) {
		TRACE(_T("The serial port handle is NULL\n"));
		return false;
	}

	::memset(&this->m_comStat, 0, sizeof(this->m_comStat));

	if (!::ClearCommError(m_hCom, &this->m_dwComErr, &m_comStat)) {
		this->m_sErrorLast.Format(_T("clear comm error err:%d\n"), ::GetLastError());
		/*	::AfxMessageBox(temp);
		*/
		TRACE(m_sErrorLast);
		return false;
	} else {
		if (pComStat) {
			*pComStat = this->m_comStat;
		}
		if (pdwErr) {
			*pdwErr = this->m_dwComErr;
		}
	}

	return true;
}

int CMegSerialPort01Info::getModemStat(DWORD *pdwMdmStat)
{
	if (INVALID_HANDLE_VALUE == m_hCom) {
		TRACE(_T("INVALID_HANDLE_VALUE == m_hCom\n"));
		return false;
	}

	this->m_dwModemStat = 0;

	if (!::GetCommModemStatus(m_hCom, &m_dwModemStat)) {
		CString temp;
		temp.Format(_T("get comm modem status err:%d \n"), ::GetLastError());
		::AfxMessageBox(temp);
		return false;
	} else {
		if (pdwMdmStat) {
			*pdwMdmStat = this->m_dwModemStat;
		}
	}

	return true;

}

int CMegSerialPort01Info::getEvtMask(DWORD *pdwEvtMask)
{
	if (INVALID_HANDLE_VALUE == m_hCom) {
		//	TRACE(_T("The serial port is not opened\n"));
		return false;
	}

	this->m_dwEvtMask = 0;

	if (!::GetCommMask(m_hCom, &m_dwEvtMask)) {
		CString temp;
		temp.Format(_T("getEvtMask err:%d \n"), ::GetLastError());
		AfxMessageBox(temp);
		return false;
	} else {
		if (pdwEvtMask) {
			*pdwEvtMask = this->m_dwEvtMask;
		}
	}

	return true;

}

int CMegSerialPort01Info::getErrorStatus(void)
{
	COMSTAT comStat = { 0 };
	DWORD   dwErrors = 0;
	int nErrorCode = 0;

	if (m_hCom == INVALID_HANDLE_VALUE)
		return COMM_NOT_INITIALIZED;

	if (!ClearCommError(m_hCom, &dwErrors, &comStat))
		return COMM_NOT_PRESENT;

	if (dwErrors & CE_BREAK)
		nErrorCode |= COMM_ERR_BREAK;

	if (dwErrors & CE_FRAME)
		nErrorCode |= COMM_ERR_FRAME;

	if (dwErrors & CE_RXPARITY)
		nErrorCode |= COMM_ERR_PARITY;

	if (dwErrors & CE_OVERRUN)
		nErrorCode |= COMM_ERR_OVERRUN;

	return nErrorCode;
}

CString CMegSerialPort01Info::getComPortName(void)
{
	return this->m_stCurrentPortName;
}

int CMegSerialPort01Info::checkSetableParams(BOOL bShowInfo)
{
	if (!isOpen()) return false;

	CString s, sCommPropt;
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	 m_commProp.wPacketLength = sizeof(this->m_commProp);
	if (!GetCommProperties(this->m_hCom, &this->m_commProp)) {
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}

	//communication parameters;
	s.Format(_T("Changeable serial port parameters:%d \n"), this->m_commProp.dwSettableParams);
	sCommPropt += s;
	if (this->m_commProp.dwSettableParams & SP_BAUD) {
		s.Format(_T("Baud rate \n"));
		sCommPropt += s;
	}
	if (this->m_commProp.dwSettableParams & SP_DATABITS) {
		s.Format(_T("Data bits \n"));
		sCommPropt += s;
	}
	if (this->m_commProp.dwSettableParams & SP_HANDSHAKING) {
		s.Format(_T("Handshaking (flow control) \n"));
		sCommPropt += s;
	}
	if (this->m_commProp.dwSettableParams & SP_PARITY) {
		s.Format(_T("Parity \n"));
		sCommPropt += s;
	}

	if (this->m_commProp.dwSettableParams & SP_PARITY_CHECK) {
		s.Format(_T("Parity checking \n"));
		sCommPropt += s;
	}
	if (this->m_commProp.dwSettableParams & SP_RLSD) {
		s.Format(_T("RLSD (receive-line-signal-detect) \n"));
		sCommPropt += s;
	}
	if (this->m_commProp.dwSettableParams & SP_STOPBITS) {
		s.Format(_T(" Stop bits \n"));
		sCommPropt += s;
	}

	if (bShowInfo) {
		AfxMessageBox(sCommPropt);
	}

	return true;
}


DWORD CMegSerialPort01Info::getMaxBaud()
{
	if (!isOpen()) return 0;

	CString s;// sCommPropt;
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	m_commProp.wPacketLength = sizeof(this->m_commProp);
	if (!GetCommProperties(this->m_hCom, &this->m_commProp)) {
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}

	if (!m_commProp.dwSettableBaud) return 0;
	else return m_commProp.dwMaxBaud;
}


WORD CMegSerialPort01Info::getSetableDataBits()
{
	if (!isOpen()) return 0;

	CString s;
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	m_commProp.wPacketLength = sizeof(this->m_commProp);
	if (!GetCommProperties(this->m_hCom, &this->m_commProp)) {
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}
	if (this->m_commProp.wSettableData & DATABITS_5) {
		return 5;
	}
	if (this->m_commProp.wSettableData & DATABITS_6) {
		return 6;
	}
	if (this->m_commProp.wSettableData & DATABITS_7) {
		return 7;
	}
	if (this->m_commProp.wSettableData & DATABITS_8) {
		return 8;

	}
	if (this->m_commProp.wSettableData & DATABITS_16) {
		return 16;

	}
	if (this->m_commProp.wSettableData & DATABITS_16X) {
		return 20;

	}
	return 0;
}


int CMegSerialPort01Info::getInternalBufSz(DWORD& dwIn, DWORD& dwOut)
{
	if (!isOpen()) return 0;

	CString s;
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	m_commProp.wPacketLength = sizeof(this->m_commProp);
	if (!GetCommProperties(this->m_hCom, &this->m_commProp)) {
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}
	dwIn = m_commProp.dwCurrentRxQueue;
	dwOut = m_commProp.dwCurrentTxQueue;
	return true;
}


int CMegSerialPort01Info::getStopbits(WORD& dwStopBits, float& fBits)
{
	if (!isOpen()) return 0;

	CString s;
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	m_commProp.wPacketLength = sizeof(this->m_commProp);
	if (!GetCommProperties(this->m_hCom, &this->m_commProp)) {
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}

	if (STOPBITS_10 & m_commProp.wSettableStopParity) {
		dwStopBits = STOPBITS_10;
		fBits = 1;
	} else if (STOPBITS_15 & m_commProp.wSettableStopParity) {
		dwStopBits = STOPBITS_15;
		fBits = 1.5;
	} else if (STOPBITS_20 & m_commProp.wSettableStopParity) {
		dwStopBits = STOPBITS_20;
		fBits = 2.0;
	} else {
		dwStopBits = 0;
		fBits = 0;
		return false;
	}

	return true;

	/*
	Stop bits sent at the end of every character allow the receiving signal hardware
	to detect the end of a character and to resynchronise with the character stream. 
	Electronic devices usually use one stop bit. If slow electromechanical teleprinters are used,
	one-and-one half or two stop bits are required. 
	
	*/
}


int CMegSerialPort01Info::getParityBits(WORD& dwParityBits)
{
	if (!isOpen()) return 0;

	CString s;
	::memset(&this->m_commProp, 0, sizeof(this->m_commProp));
	m_commProp.wPacketLength = sizeof(this->m_commProp);
	if (!GetCommProperties(this->m_hCom, &this->m_commProp)) {
		s.Format(_T("Get communication properties error:%d \n"), ::GetLastError());
		this->m_sErrorLast = s;
		TRACE(s);
		return false;
	}

	if (PARITY_NONE & m_commProp.wSettableStopParity) {
		dwParityBits = PARITY_NONE;
		m_nParityBits = SP_PARITY_NONE;
	} else if (STOPBITS_15 & m_commProp.wSettableStopParity) {
		dwParityBits = PARITY_ODD;
		m_nParityBits = SP_PARITY_ODD;
	} else if (STOPBITS_20 & m_commProp.wSettableStopParity) {
		dwParityBits = PARITY_EVEN;
		m_nParityBits = SP_PARITY_EVEN;
	} else if (PARITY_MARK  & m_commProp.wSettableStopParity){
		dwParityBits = PARITY_MARK;
		m_nParityBits = SP_PARITY_MARK;
 	} else if (PARITY_SPACE & m_commProp.wSettableStopParity){
		dwParityBits = PARITY_SPACE;
		m_nParityBits = SP_PARITY_SPACE;
	}

	return true;

	/*
	Parity is a method of detecting errors in transmission. When parity is used with a 
	serial port, an extra data bit is sent with each data character, arranged so that 
	the number of 1 bits in each character, including the parity bit, is always odd or always even. 
	If a byte is received with the wrong number of 1s, then it must have been corrupted. 
	However, an even number of errors can pass the parity check. 
	*/
}
