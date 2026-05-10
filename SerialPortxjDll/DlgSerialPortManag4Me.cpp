// DlgSerialPortManag4Me.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSerialPortManag4Me.h"
#include "afxdialogex.h"

#include "MeComEnumser.h"


IMPLEMENT_DYNAMIC(CDlgSerialPortManag4Me, CDialogEx)

CDlgSerialPortManag4Me::CDlgSerialPortManag4Me(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSerialPortManag4Me::IDD, pParent)
	, m_pFaceMegSerialPort(NULL)
	, m_sDlgTitle(COMS_MANAGER_TITLE)
	, m_bSelectConnect(true)
	, m_bSynchronizeRW(FALSE)
	, m_pComAct(NULL)
	, m_sComActName(_T(""))
{

}

CDlgSerialPortManag4Me::~CDlgSerialPortManag4Me()
{
}

void CDlgSerialPortManag4Me::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_VOLUME_ITEM, m_listCom4me);
	DDX_Control(pDX, IDOK, m_btnOkConnect);
	DDX_Check(pDX, IDC_CK_SYNCHRONIZE, m_bSynchronizeRW);
	DDX_Text(pDX, IDC_EDIT_COM_ACT_NAME, m_sComActName);
}


BEGIN_MESSAGE_MAP(CDlgSerialPortManag4Me, CDialogEx)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_VOLUME_ITEM, &CDlgSerialPortManag4Me::OnLvnItemchangedListSrPortItem)
	ON_WM_SIZE()
	ON_COMMAND(ID_PORTS_GETSERIALPORTINFO, &CDlgSerialPortManag4Me::OnPortsGetserialportinfo)
	ON_COMMAND(ID_PORTS_OPEN_ALLPORTS, &CDlgSerialPortManag4Me::OnPortsOpenAllPorts)
	ON_COMMAND(ID_PORTS_GETALLPORTINFO, &CDlgSerialPortManag4Me::OnPortsGetallportinfo)
	ON_BN_CLICKED(IDOK, &CDlgSerialPortManag4Me::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_CANCEL, &CDlgSerialPortManag4Me::OnBnClickedBtnCancel)
	ON_BN_CLICKED(IDC_BTN_UPDATE_PORTS, &CDlgSerialPortManag4Me::OnBnClickedBtnUpdatePorts)
	ON_COMMAND(ID_PORTS_OPENSELECTEDSYNC, &CDlgSerialPortManag4Me::OnPortsOpenselectedsync)
	ON_COMMAND(ID_PORTS_OPENSELECTEDOVERLAPPED, &CDlgSerialPortManag4Me::OnPortsOpenselectedoverlapped)
END_MESSAGE_MAP()


void CDlgSerialPortManag4Me::OnLvnItemchangedListSrPortItem(NMHDR *pNMHDR, LRESULT *pResult)
{
	UpdateData();

	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	m_sDlgTitle = "Serial Port Manager->No Selection";
	if (m_listCom4me.m_pFaceMegSerialPort) {
		int i = this->m_listCom4me.findSrPortItem(pNMLV->iItem);
		m_pComAct= m_listCom4me.m_pFaceMegSerialPort->getSerialPort4Id(-1, false);
		if (m_pComAct) {
			m_sDlgTitle.Format(_T("Serial Port Manager => %s"), m_pComAct->m_stCurrentPortName);
			m_sComActName = m_pComAct->m_stCurrentPortName;
		}
	}

	SetWindowText(m_sDlgTitle);

	UpdateData(false);

	*pResult = 0;
}


BOOL CDlgSerialPortManag4Me::OnInitDialog()
{
	CDialogEx::OnInitDialog();
 
	SetIcon(AfxGetApp()->LoadIcon(IDI_ICON_SERIAL), true);

	//define report style;
	long  lStyle, lStyleOld;
	lStyle = LVS_REPORT | LVS_ALIGNLEFT;
	lStyleOld = GetWindowLong(m_listCom4me.m_hWnd, GWL_STYLE);
	lStyleOld &= ~(LVS_TYPEMASK);  // turn off all the style (view mode) bits
	lStyleOld |= lStyle;           // Set the new style for the control
	SetWindowLong(m_listCom4me.m_hWnd, GWL_STYLE, lStyleOld);

	//initialization icon;
	m_listCom4me.initSrPortListCtlIcon();
	m_listCom4me.updateListSrPortItem();

	if (m_bSelectConnect) {
		m_btnOkConnect.SetWindowTextW(_T("Connect"));
	} else {
		m_btnOkConnect.SetWindowTextW(_T("Exit"));
 	}

	this->data2dlg();

	this->UpdateData(false);
 
	return TRUE;
}


void CDlgSerialPortManag4Me::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (this->m_listCom4me.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_listCom4me.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listCom4me.SetWindowPlacement(&wp);
	}

}


void CDlgSerialPortManag4Me::OnPortsOpenAllPorts()
{
	CWaitCursor wc;
	dlg2data();
	if (!m_pFaceMegSerialPort) return;
 	m_pFaceMegSerialPort->openAllPorts(m_bSynchronizeRW);
	m_listCom4me.updateListSrPortItem();
}


void CDlgSerialPortManag4Me::OnPortsGetserialportinfo()
{
	CWaitCursor wc;
	if (!m_pFaceMegSerialPort) return;

	CString s, ss;
	int n = m_pFaceMegSerialPort->m_paSerialPort.GetSize();
	for (int i = 0; i < n; i++) {
		CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_pFaceMegSerialPort->m_paSerialPort.GetAt(i);
		if (pCom) {
			pCom->getDcb(NULL);
			s += m_pFaceMegSerialPort->getDbcInfo(&pCom->m_dcb);
			s += "\n\n";
 		}
	}

	m_richInfo.showRichInfo(s, "Serial Port DCB information");

 }


void CDlgSerialPortManag4Me::OnPortsGetallportinfo()
{
	CWaitCursor wc;
	if (!m_pFaceMegSerialPort) return;
	m_pFaceMegSerialPort->closeAllPorts();

	CMeComEnumser ce;
	CString s = ce.getComInfo();
 
	m_richInfo.showRichInfo(s, "Serial Port DCB information");
}


void CDlgSerialPortManag4Me::OnBnClickedOk()
{
	dlg2data();
	CDialogEx::OnOK();
}


void CDlgSerialPortManag4Me::OnBnClickedBtnCancel()
{

}


void CDlgSerialPortManag4Me::OnBnClickedBtnUpdatePorts()
{
	CWaitCursor wc;
	data2dlg();
  	m_listCom4me.updateListSrPortItem();
}


int CDlgSerialPortManag4Me::data2dlg()
{
	if (m_pFaceMegSerialPort) {
		m_bSynchronizeRW = m_pFaceMegSerialPort->m_bOpenAllSyn;
		if (!m_pComAct) {
			m_pComAct = m_pFaceMegSerialPort->getSerialPort4Id(-1,true);
 		}
 		if (m_pComAct) {
			m_sComActName = m_pComAct->m_stCurrentPortName;
		} 
 	}
	UpdateData(false);

	return true;
}


int CDlgSerialPortManag4Me::dlg2data()
{
	UpdateData();
	if (m_pFaceMegSerialPort) {
		 m_pFaceMegSerialPort->m_bOpenAllSyn= m_bSynchronizeRW;
	}

	return true;
}


void CDlgSerialPortManag4Me::OnPortsOpenselectedsync()
{
	if (m_pComAct) {
		m_pComAct->openRW(m_pComAct->m_stCurrentPortName, true, false);
	} else {
		AfxMessageBox(_T("Please open and select a port first!"));
	}
}


void CDlgSerialPortManag4Me::OnPortsOpenselectedoverlapped()
{
	if (m_pComAct) {
		m_pComAct->openRW(m_pComAct->m_stCurrentPortName, false, false);
	} else {
		AfxMessageBox(_T("Please open and select a port first!"));
	}
}
