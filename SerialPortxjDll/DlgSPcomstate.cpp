// DlgSPcomstate.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgSPcomstate.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgSPcomstate dialog


CDlgSPcomstate::CDlgSPcomstate(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSPcomstate::IDD, pParent)
	, m_pMegSerialPort06ReadOL(NULL)
	, m_bCom4MegEeg(0)
{
	//{{AFX_DATA_INIT(CDlgSPcomstate)
	m_dwInQue = 0;
	m_dwOutQue = 0;
	m_sSPerror = _T("");
	//}}AFX_DATA_INIT
}


void CDlgSPcomstate::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgSPcomstate)
	DDX_Control(pDX, IDC_CHECK_XOFF_SENT, m_ckXOFFsent);
	DDX_Control(pDX, IDC_CHECK_XOFF_HOLD, m_ckXOFFhold);
	DDX_Control(pDX, IDC_CHECK_TX_WAIT, m_ckTXwait);
	DDX_Control(pDX, IDC_CHECK_RLSD_HOLD, m_ckRLSDhold);
	DDX_Control(pDX, IDC_CHECK_RLSD_ON, m_ckRSLDon);
	DDX_Control(pDX, IDC_CHECK_RING_ON, m_ckRingOn);
	DDX_Control(pDX, IDC_CHECK_EOF_SENT, m_ckEOFsent);
	DDX_Control(pDX, IDC_CHECK_DSR_ON, m_ckDSRon);
	DDX_Control(pDX, IDC_CHECK_DSR_HOLD, m_ckDSRhold);
	DDX_Control(pDX, IDC_CHECK_CTS_ON, m_ckCTSon);
	DDX_Control(pDX, IDC_CHECK_CTS_HOLD, m_ckCTShold);
	DDX_Text(pDX, IDC_EDIT_INQUE, m_dwInQue);
	DDX_Text(pDX, IDC_EDIT_OUTUE, m_dwOutQue);
	DDX_Text(pDX, IDC_RE_SPERR, m_sSPerror);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgSPcomstate, CDialog)
	//{{AFX_MSG_MAP(CDlgSPcomstate)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgSPcomstate message handlers

int CDlgSPcomstate::SPComstate2DlgCtl()
{
	COMSTAT comStat={0};
	DWORD dwErr=0;
	if (m_bCom4MegEeg) {
		if (!this->m_pMegSerialPort06ReadOL) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}


		if (!m_pMegSerialPort06ReadOL->getComStat(&comStat, &dwErr)) {
			::AfxMessageBox(_T("Get communication port stat error"));
			return false;
		}
	} else {
		if (!this->m_pSerialPortxj4Default) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}


		if (!m_pSerialPortxj4Default->getComStat(&comStat, &dwErr)) {
			::AfxMessageBox(_T("Get communication port stat error"));
			return false;
		}
	}


	this->m_ckCTShold.SetCheck( comStat.fCtsHold);
	this->m_ckDSRhold.SetCheck( comStat.fDsrHold);
	this->m_ckEOFsent.SetCheck( comStat.fEof);
	this->m_ckRLSDhold.SetCheck( comStat.fRlsdHold);
	this->m_ckTXwait.SetCheck( comStat.fTxim);
	this->m_ckXOFFhold.SetCheck( comStat.fXoffHold);
	this->m_ckXOFFsent.SetCheck( comStat.fXoffSent);
	this->m_dwInQue =  comStat.cbInQue;
	this->m_dwOutQue =  comStat.cbOutQue;

	//check error;
	CString sErr;
	if(dwErr & CE_RXOVER){
		this->m_sSPerror += "Receive Queue overflow \n";
	}
	if(dwErr & CE_OVERRUN){
		this->m_sSPerror += "Receive Overrun Error \n";
	}
	if(dwErr & CE_RXPARITY){
		this->m_sSPerror += " Receive Parity Error \n";
	}
	if(dwErr & CE_FRAME){
		this->m_sSPerror += " Receive Framing error \n";
	}
	if(dwErr & CE_BREAK){
		this->m_sSPerror += " Break Detected \n";
	}
	if(dwErr & CE_TXFULL){
		this->m_sSPerror += " TX Queue is full\n";
	}
	if(dwErr & CE_PTO){
		this->m_sSPerror += " LPTx Timeout \n";
	}
	if(dwErr & CE_IOE){
		this->m_sSPerror += " LPTx I/O Error\n";
	}
	if(dwErr & CE_DNS){
		this->m_sSPerror += " LPTx Device not selected \n";
	}
	if(dwErr & CE_OOP){
		this->m_sSPerror += " LPTx Out-Of-Paper \n";
	}
	if(dwErr & CE_MODE){
		this->m_sSPerror += " Requested mode unsupported \n";
	}

	this->UpdateData(false);

	return true;

}

int CDlgSPcomstate::SPModemStatus2DlgCtl()
{
	//Get modem status information;
	DWORD modemStatus = 0;
	if (m_bCom4MegEeg) {
		//check condition;
		if (!this->m_pMegSerialPort06ReadOL) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->isOpen()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pMegSerialPort06ReadOL->getModemStat(&modemStatus)) {
			::AfxMessageBox(_T("get modem status error"));
			return false;
		}
	} else {
		//check condition;
		if (!this->m_pSerialPortxj4Default) {
			::AfxMessageBox(_T("Please initialize serial port first"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->isSerialPortOpening()) {
			::AfxMessageBox(_T("The serial port is not opened"));
			return false;
		}

		if (!this->m_pSerialPortxj4Default->getModemStat(&modemStatus)) {
			::AfxMessageBox(_T("get modem status error"));
			return false;
		}
	}


	this->m_ckCTSon.SetCheck(((MS_CTS_ON & modemStatus) == MS_CTS_ON));
	this->m_ckDSRon.SetCheck(((MS_DSR_ON & modemStatus) == MS_DSR_ON));
	this->m_ckRingOn.SetCheck(((MS_RING_ON & modemStatus) == MS_RING_ON));
	this->m_ckRSLDon.SetCheck(((MS_RLSD_ON & modemStatus) == MS_RLSD_ON));

	this->UpdateData(false);

	return true;
}

BOOL CDlgSPcomstate::OnInitDialog() 
{
	CDialog::OnInitDialog();
	

	this->SPModemStatus2DlgCtl();
	this->SPComstate2DlgCtl();

	this->UpdateData(false);

	return TRUE; 
}

int CDlgSPcomstate::refreshSPInfo()
{
	this->SPModemStatus2DlgCtl();
	this->SPComstate2DlgCtl();

	return this->UpdateData(false);
}
