#include "stdafx.h"
#include "MegSerialPort05Event.h"

UINT functCheckMePortEvt(LPVOID pPE)
{

	CMegSerialPort07Xevent *pPortEvt = (CMegSerialPort07Xevent*)pPE;

	if (!pPortEvt) return false;

	do {
		if (pPortEvt->waitCommEvtX(NULL)) {
			if (pPortEvt->m_dwEvtWait && EV_RXCHAR) {
				pPortEvt->readOL2string();
			} else {
				pPortEvt->checkPortEvt();//check the event;
			}
		}
	} while (pPortEvt->m_bWaitCommEvt);

	AfxEndThread(0);

	return 0;
}

CMegSerialPort07Xevent::CMegSerialPort07Xevent()
{
	this->m_bIsReading = false;
	this->m_dwReadSizeTotal = 0;
	this->m_dwReadSizeCurnt = 0;

	//m_pOLEvt = NULL;
	//m_pOLEvt->Internal = 0;
	//m_pOLEvt->InternalHigh = 0;
	//m_pOLEvt->Offset = 0;
	//m_pOLEvt->OffsetHigh = 0;
	//m_pOLEvt->hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);//manual set, initial false;
	//if (NULL == m_pOLEvt->hEvent) {
	//	::AfxMessageBox(_T("Error in: create waiting port event "));
	//}
}


CMegSerialPort07Xevent::~CMegSerialPort07Xevent()
{
	this->monitPortEvtEnd();
	closeDeleteOlEvt();
}


int CMegSerialPort07Xevent::checkPortEvt()
{
	//check condition;

	if (!this->isOpen()) {
		return false;
	}
	if (!this->m_bWaitCommEvt) {
		return false;
	}

	//this->waitCommEvtX();

	//just for use trace the return from wait funcion;
	if (this->m_sEvtW.GetLength() > 1024) this->m_sEvtW.Empty();
	if (m_dwEvtWaitLast == this->m_dwEvtWait) return true;//same, no mean to check;

	//CString tempEW;
	//if(m_dwEvtWait == 0){
	//	tempEW.Format(_T("%s\n"), _T("Unknown port event");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("Unknown port event\n");
	//}
	//if(m_dwEvtWait & EV_RXCHAR){
	//	tempEW.Format(_T("%s\n"), _T("EV_RXCHAR A character was received and placed in the input buffer.");
	//	this->m_strEvtWaitLog += tempEW;
	//	//TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_RXCHAR \n");
	//	//this->readPort2string(); //read the port data;
	//}

	//if(m_dwEvtWait & EV_BREAK){
	//	tempEW.Format(_T("%s\n"), _T("V_BREAK A break was detected on input\n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_BREAK \n");
	//}
	//if(m_dwEvtWait & EV_CTS){
	//	tempEW.Format(_T("%s\n"), _T("EV_CTS The CTS (clear-to-send) signal changed state\n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_CTS \n");
	//}
	//if(m_dwEvtWait & EV_DSR){
	//	tempEW.Format(_T("%s\n"), _T("EV_DSR The DSR (data-set-ready) signal changed state. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_DSR \n");
	//}
	//if(m_dwEvtWait &EV_ERR){
	//	tempEW.Format(_T("%s\n"), _T("EV_ERR A line-status error occurred. Line-status errors are CE_FRAME, CE_OVERRUN, and CE_RXPARITY.\n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_ERR \n");
	//}
	//if(EV_EVENT1 & m_dwEvtWait){
	//	tempEW.Format(_T("%s\n"), _T("EV_EVENT1 An event of the first provider-specific type occured. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_EVENT1 \n");
	//}
	//if(m_dwEvtWait & EV_EVENT2){
	//	tempEW.Format(_T("%s\n"), _T("EV_EVENT2 An event of the second provider-specific type occured. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_EVENT2 \n");
	//}
	//if(m_dwEvtWait & EV_PERR){
	//	tempEW.Format(_T("%s\n"), _T("EV_PERR A printer error occured. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_PERR \n");
	//}
	//if(m_dwEvtWait & EV_RING){
	//	tempEW.Format(_T("%s\n"), _T("EV_RING A ring indicator was detected. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_RING \n");
	//}
	//if(m_dwEvtWait & EV_RLSD){
	//	tempEW.Format(_T("%s\n"), _T("EV_RLSD The RLSD (receive-line-signal-detect) signal changed state.\n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_RLSD \n");
	//}
	//if(m_dwEvtWait & EV_RX80FULL){
	//	tempEW.Format(_T("%s\n"), _T("EV_RX80FULL The receive buffer is 80 percent full. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_RX80FULL \n");
	//}
	//if(m_dwEvtWait & EV_RXFLAG){
	//	tempEW.Format(_T("%s\n"), _T("EV_RXFLAG The event character was received and placed in the input buffer. The event character is specified in the device's DCB structure which is applied to a serial port by using the SetCommState function. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_RXFLAG \n");
	//}
	//if(m_dwEvtWait & EV_TXEMPTY){
	//	tempEW.Format(_T("%s\n"), _T("EV_TXEMPTY The last character in the output buffer was sent. \n");
	//	this->m_strEvtWaitLog += tempEW;
	//	TRACE(tempEW);
	//	this->m_sEvtW += _T("EV_TXEMPTY \n");
	//}
	//
	//m_dwEvtWaitLast = m_dwEvtWait;

	return true;
}



int CMegSerialPort07Xevent::monitPortEvtBegin()
{
	if (this->m_bWaitCommEvt) {
		return false; //now is is monitored;
	}
	if (!m_pOLEvt) return false;

	if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_pOLEvt->hEvent, 0)) {
		return false;//not signalled;
	}
	this->m_bWaitCommEvt = true;
	this->m_bWaitWaitEvtHandle = false;
	::AfxBeginThread(functCheckMePortEvt, this);

	return true;
}

int CMegSerialPort07Xevent::monitPortEvtEnd()
{
	this->m_bWaitCommEvt = false;
	return true;
}


int CMegSerialPort07Xevent::waitCommEvtX(DWORD *pdwEvt)
{
	if (pdwEvt) {
		*pdwEvt = 0;
	}
	//check condition;
	if (!this->isOpen()) {
		::AfxMessageBox(_T("Waiting for NULL communication event"));
		return false;
	}
	if (!this->m_bWaitCommEvt) {
		return false;
	}
	if (this->m_bWaitWaitEvtHandle) {//is waiting;
		return false;
	}
	//wait comm event;
	if (NULL == m_pOLEvt->hEvent) {
		//manual reset, initial false;
		m_pOLEvt->hEvent = ::CreateEvent(NULL, TRUE, FALSE, NULL);//must be manually reset, not auto which after a single waiting thread has been released it will auto set;
		if (NULL == m_pOLEvt->hEvent) {
			::AfxMessageBox(_T("Error in: create waiting port event "));
			return false;
		}
	}

	m_pOLEvt->Internal = 0;
	m_pOLEvt->InternalHigh = 0;
	m_pOLEvt->Offset = 0;
	m_pOLEvt->OffsetHigh = 0;
	//::ResetEvent(this->m_pOLEvt->hEvent);
	::SetEvent(this->m_pOLEvt->hEvent);

	this->m_dwEvtWait = 0;
	if (!::WaitCommEvent(this->m_hCom, &m_dwEvtWait, m_pOLEvt)) {
		if (ERROR_IO_PENDING == ::GetLastError()) {
			//TRACE(_T("Wait port event \n"));
			this->m_bWaitWaitEvtHandle = true;
			if (!this->waitCommEvtHandleSignal(this->m_uCommEvtWaitTime)) { //here we are waiting;
				this->m_bWaitWaitEvtHandle = false;
				::SetEvent(this->m_pOLEvt->hEvent);//signal it;
				return false;
			}
			this->m_bWaitWaitEvtHandle = false;
		} else {
			CString s;
			s.Format(_T("Error in: wait port event:%d \n"), ::GetLastError());
			TRACE(s);
			::SetEvent(this->m_pOLEvt->hEvent);//signal it;
			return false;
		}
	}
	//successful
	::SetEvent(this->m_pOLEvt->hEvent);//signal it;
	if (pdwEvt) {
		*pdwEvt = this->m_dwEvtWait;
	}
	return true;
}

int CMegSerialPort07Xevent::waitCommEvtHandleSignal(DWORD dwEvtWaitTime)
{
	while (m_bWaitCommEvt) {
		DWORD dwWFSO = ::WaitForSingleObject(this->m_pOLEvt->hEvent, dwEvtWaitTime);//at least 10 ms for write;
		DWORD dwUndefined = 0;
		DWORD dwE;
		switch (dwWFSO) {
			case WAIT_OBJECT_0:
				if (!::GetOverlappedResult(this->m_hCom, m_pOLEvt, &dwUndefined, FALSE)) {
					dwE = ::GetLastError();
					if (dwE == ERROR_IO_INCOMPLETE) {
						this->m_sErrorLast = "Wait event is still pending";
						return false;
					} else {
						this->m_sErrorLast.Format(_T("waitWriteResult2End results error:%d\n"), dwE);
						return false;
					}
				} else {
					this->m_sErrorLast = "Wait event ok \n";
					//will process write bits in future;
					return true;
				}//need else;
			case WAIT_TIMEOUT:
				continue;
				break;
			default:
				dwE = ::GetLastError();
				this->m_sErrorLast.Format(_T("Wait Event failed \n"));
				TRACE(this->m_sErrorLast);
		}
	}
	return false;;
}

int CMegSerialPort07Xevent::closeDeleteOlEvt()
{
	if (!m_pOLEvt) return false;

	if (m_pOLEvt->hEvent) {
		::CloseHandle(m_pOLEvt->hEvent);
	}

	delete m_pOLEvt;
	m_pOLEvt = NULL;

	return true;
}
