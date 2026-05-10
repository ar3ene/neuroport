// DlgSPwaitEvtLog.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgSPwaitEvtLog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSPwaitEvtLog dialog


CDlgSPwaitEvtLog::CDlgSPwaitEvtLog(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSPwaitEvtLog::IDD, pParent)
	, m_pMegSerialPort06ReadOL(NULL)
	, m_bSerialPort4MegEeg(0)
{
 
	m_strSPevtLog = _T("");
 
	this->m_pSerialPortxj4Default = NULL;
	this->m_bWaitCommEvt = false;

}


void CDlgSPwaitEvtLog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSPwaitEvtLog)
	DDX_Text(pDX, IDC_RE_WAITEVTLOG, m_strSPevtLog);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSPwaitEvtLog, CDialog)
	//{{AFX_MSG_MAP(CDlgSPwaitEvtLog)
	ON_BN_CLICKED(ID_BTN_CLEAR, OnBtnClear)
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSPwaitEvtLog message handlers


void CDlgSPwaitEvtLog::OnBtnClear() 
{
	this->m_strSPevtLog.Empty();
	this->UpdateData(false);
}

void CDlgSPwaitEvtLog::OnCancel() 
{
	this->m_pSerialPortxj4Default = NULL;

	CDialog::OnCancel();
}


BOOL CDlgSPwaitEvtLog::OnInitDialog() 
{
	CDialog::OnInitDialog();

	if (m_bSerialPort4MegEeg) {
		if (this->m_pMegSerialPort06ReadOL) {
			this->m_pMegSerialPort06ReadOL->monitPortEvtBegin();
		}
	} else {
		if (this->m_pSerialPortxj4Default) {
			this->m_pSerialPortxj4Default->monitPortEvtBegin();
		}
	}


	this->SetTimer(TIME_WAIT_SPEVT,TIME_WAIT_SPEVT,NULL);
	
	return TRUE;  
}

int CDlgSPwaitEvtLog::getPortEvt()
{
	if (m_bSerialPort4MegEeg) {
		//check condition;
		if (this->m_bWaitCommEvt) {
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL) {
			return false;
		}
		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			return false;
		}
	} else {
		//check condition;
		if (this->m_bWaitCommEvt) {
			return false;
		}

		if (!this->m_pSerialPortxj4Default) {
			return false;
		}
		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			return false;
		}
	}

	/*
	DWORD dwMask = EV_BREAK | EV_CTS | EV_DSR | EV_ERR | EV_RING | EV_RLSD|EV_RXCHAR | EV_RXFLAG|EV_TXEMPTY;
	DWORD dwEvt = 0;
	DWORD dwTime = 3000; //ms;
	this->KillTimer(TIME_WAIT_SPEVT);

	this->m_pSerialPortxj4Default->waitCommEvtX(dwMask,dwEvt,dwTime);
		//just for use trace the return from wait funcion;
		CString tempEW;
		switch(dwEvt){
		case EV_RXCHAR:
			tempEW.Format("%s\n"),"EV_RXCHAR A character was received and placed in the input buffer."));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_BREAK:
			tempEW.Format(_T("%s"),"V_BREAK A break was detected on input\n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_CTS:
			tempEW.Format(_T("%s"),"EV_CTS The CTS (clear-to-send) signal changed state\n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_DSR:
			tempEW.Format(_T("%s"),"EV_DSR The DSR (data-set-ready) signal changed state. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_ERR:
			tempEW.Format(_T("%s"),"EV_ERR A line-status error occurred. Line-status errors are CE_FRAME, CE_OVERRUN, and CE_RXPARITY.\n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_EVENT1:
			tempEW.Format(_T("%s"),"EV_EVENT1 An event of the first provider-specific type occured. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_EVENT2:
			tempEW.Format(_T("%s"),"EV_EVENT2 An event of the second provider-specific type occured. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_PERR:
			tempEW.Format(_T("%s"),"EV_PERR A printer error occured. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_RING:
			tempEW.Format(_T("%s"),"EV_RING A ring indicator was detected. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_RLSD:
			tempEW.Format(_T("%s"),"EV_RLSD The RLSD (receive-line-signal-detect) signal changed state.\n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_RX80FULL:
			tempEW.Format(_T("%s"),"EV_RX80FULL The receive buffer is 80 percent full. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_RXFLAG:
			tempEW.Format(_T("%s"),"EV_RXFLAG The event character was received and placed in\n"),
				"the input buffer. The event character is specified in the device's DCB structure\n," ,
				"which is applied to a serial port by using the SetCommState function. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		case EV_TXEMPTY:
			tempEW.Format(_T("%s"),"EV_TXEMPTY The last character in the output buffer was sent. \n"));
			this->m_strSPevtLog += tempEW;
			TRACE(tempEW);
			break;
		default:
			this->SetTimer(TIME_WAIT_SPEVT,TIME_WAIT_SPEVT,NULL);
			return false;
			//nothing happen;
		}

	this->UpdateData(false);
	this->SetTimer(TIME_WAIT_SPEVT,TIME_WAIT_SPEVT,NULL);
	*/
	return true;
}

BOOL CDlgSPwaitEvtLog::DestroyWindow() 
{
	return CDialog::DestroyWindow();
}

void CDlgSPwaitEvtLog::OnTimer(UINT_PTR nIDEvent) 
{

	if (nIDEvent == TIME_WAIT_SPEVT) {
		if (m_bSerialPort4MegEeg) {
			if (this->m_pMegSerialPort06ReadOL) {
				if (this->m_pMegSerialPort06ReadOL->isOpen()) {
					if (this->m_pMegSerialPort06ReadOL->m_strEvtWaitLog.GetLength()) {
						this->m_strSPevtLog += this->m_pMegSerialPort06ReadOL->m_strEvtWaitLog;
						this->m_pMegSerialPort06ReadOL->m_strEvtWaitLog.Empty();
						this->UpdateData(false);
					}
				}
			}
		} else {
			if (this->m_pSerialPortxj4Default) {
				if (this->m_pSerialPortxj4Default->isSerialPortOpening()) {
					if (this->m_pSerialPortxj4Default->m_strEvtWaitLog.GetLength()) {
						this->m_strSPevtLog += this->m_pSerialPortxj4Default->m_strEvtWaitLog;
						this->m_pSerialPortxj4Default->m_strEvtWaitLog.Empty();
						this->UpdateData(false);
					}
				}
			}
		}

	}

	CDialog::OnTimer(nIDEvent);
}


