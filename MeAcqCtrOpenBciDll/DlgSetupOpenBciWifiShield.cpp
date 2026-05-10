// DlgSetupOpenBciWifiShield.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSetupOpenBciWifiShield.h"
#include "afxdialogex.h"


// CDlgSetupOpenBciWifiShield dialog

IMPLEMENT_DYNAMIC(CDlgSetupOpenBciWifiShield, CDialogEx)

CDlgSetupOpenBciWifiShield::CDlgSetupOpenBciWifiShield(CWnd* pParent /*=NULL*/)
: CDialogEx(CDlgSetupOpenBciWifiShield::IDD, pParent)
, m_pFaceBoardShim(NULL)
, m_pExgDriver(NULL)
, m_pWifiUtility(NULL)
//, m_sNodeNameTcp(_T(OPENBCI_WIFI_IPADRES))
//, m_sServiceName(_T(OPENBCI_WIFI_SERVICENAME))
//, m_sNodeNameUdp(_T(OPENBCI_WIFI_IPADRES))
//, m_sServiceNameUdp(_T(OPENBCI_WIFI_SERVICENAME))
, m_sNodeNameAll(OPENBCI_WIFI_IPADRES)
, m_sServiceNameAll(OPENBCI_WIFI_SERVICENAME)
, m_nIndexAdrsHintFlag(4)	 //AI_ALL 	 Query both IP6 and IP4 with AI_V4MAPPED
, m_nIndexAdrsHintFamily(2)	  //// internetwork: UDP, TCP, etc.
, m_nIndexSocketType(0)	   //SOCK_STREAM
, m_nIndexProtocol(6)	   //IPPROTO_TCP
, m_sWifiInfo(_T(""))
, m_nAcqBufSize(MAX_CAPTURE_SAMPLES)
, m_pSsdp(NULL)
, m_pMulticast(NULL)
, m_nMonitUpdateTime(1000)
, m_uMonitorTimeID(0)
{
	AfxInitRichEdit();
	AfxInitRichEdit2();

}

CDlgSetupOpenBciWifiShield::~CDlgSetupOpenBciWifiShield()
{
}

void CDlgSetupOpenBciWifiShield::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CMB_WIFI_ADAPTOR, m_cmbWifiAdaptor);
	DDX_Control(pDX, IDC_CMB_WIFI_NETWORK, m_cmbWifiNetwork);
	DDX_Control(pDX, IDC_CMB_WIFI_ADDRESS_TCP, m_cmbAddressTcp);
	DDX_Control(pDX, IDC_CMB_WIFI_ADDRESS_UDP, m_cmbAddressUdp);
	//  DDX_Text(pDX, IDC_EDIT_NTNODENAME_TCP, m_sNodeNameTcp);
	//DDX_Text(pDX, IDC_EDIT_NTSERVICENAME_TCP, m_sServiceName);
	//  DDX_Text(pDX, IDC_EDIT_NTNODENAME_UDP, m_sNodeNameUdp);
	//  DDX_Text(pDX, IDC_EDIT_NTSERVICENAME_UDP, m_sServiceNameUdp);
	DDX_Control(pDX, IDC_CMB_WIFI_ADRS_HINT_FLAG, m_cmbNtwkAdrsHintFlag);
	DDX_Control(pDX, IDC_CMB_WIFI_ADRS_HINT_FAMILY, m_cmbNtwkAdrsHintFamily);
	DDX_Text(pDX, IDC_EDIT_NTNODENAME_ALL, m_sNodeNameAll);
	DDX_Control(pDX, IDC_CMB_WIFI_ADDRESS_ALL, m_cmbAddressAll);
	DDX_Text(pDX, IDC_RICHEDIT_INFO, m_sWifiInfo);
	DDX_Control(pDX, IDC_CMB_WIFI_ADRS_HINT_SOCKET_TYPE, m_cmbNtwkHintSocketType);
	DDX_Control(pDX, IDC_CMB_WIFI_ADRS_HINT_PROTOCOL, m_cmbNtwkHintProtocol);
	DDX_Text(pDX, IDC_EDIT_NTSERVICENAME_ALL, m_sServiceNameAll);
	DDX_Text(pDX, IDC_EDIT_ACQ_BUFF_SIZE, m_nAcqBufSize);
	DDX_Control(pDX, IDC_CMB_FIND_WIFISHIELD_TYPE, m_cmbFindWifishieldType);
	DDX_Control(pDX, IDC_CMB_SOCKSTREAM_TYPE, m_cmbSockStreamType);
}


BEGIN_MESSAGE_MAP(CDlgSetupOpenBciWifiShield, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_FIND_WIFI, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifi)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADAPTOR, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdaptor)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_NETWORK, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiNetwork)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADDRESS_TCP, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAddressTcp)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADDRESS_UDP, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAddressUdp)
	ON_BN_CLICKED(IDC_BTN_FIND_WIFI_ADDRESS_TCP, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiAddressTcp)
	ON_BN_CLICKED(IDC_BTN_FIND_WIFI_ADDRESS_UDP, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiAddressUdp)
	//ON_EN_CHANGE(IDC_EDIT_NTNODENAME_TCP, &CDlgSetupOpenBciWifiShield::OnEnChangeEditNtnodenameTcp)
	//ON_EN_CHANGE(IDC_EDIT_NTSERVICENAME_TCP, &CDlgSetupOpenBciWifiShield::OnEnChangeEditNtservicenameTcp)
	//ON_EN_CHANGE(IDC_EDIT_NTNODENAME_UDP, &CDlgSetupOpenBciWifiShield::OnEnChangeEditNtnodenameUdp)
	//ON_EN_CHANGE(IDC_EDIT_NTSERVICENAME_UDP, &CDlgSetupOpenBciWifiShield::OnEnChangeEditNtservicenameUdp)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADRS_HINT_FLAG, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintFlag)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADRS_HINT_FAMILY, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintFamily)
	ON_BN_CLICKED(IDC_BTN_FIND_WIFI_ADDRESS_ALL, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiAddressAll)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADDRESS_ALL, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAddressAll)
	ON_BN_CLICKED(IDC_BTN_LIST_IPADDRESS, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnListIpaddress)
	ON_BN_CLICKED(IDC_BTN_RESET, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnReset)
	ON_BN_CLICKED(IDC_BTN_LOCAL_IP, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnLocalIp)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADRS_HINT_SOCKET_TYPE, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintSocketType)
	ON_CBN_SELCHANGE(IDC_CMB_WIFI_ADRS_HINT_PROTOCOL, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintProtocol)
	ON_BN_CLICKED(IDC_BTN_FIND_WIFI_SHIELD_OPENBCI, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiShieldOpenbci)
	ON_BN_CLICKED(IDC_BTN_PREPARE_SESSION, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnPrepareSession)
	ON_BN_CLICKED(IDC_BTN_STREAM_START, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnStreamStart)
	ON_BN_CLICKED(IDC_BTN_STREAM_STOP, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnStreamStop)
	ON_BN_CLICKED(IDC_BTN_RELEASE_SESSION, &CDlgSetupOpenBciWifiShield::OnBnClickedBtnReleaseSession)
	ON_EN_CHANGE(IDC_RICHEDIT_INFO, &CDlgSetupOpenBciWifiShield::OnEnChangeRicheditInfo)
	ON_WM_TIMER()
	ON_CBN_SELCHANGE(IDC_CMB_FIND_WIFISHIELD_TYPE, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbFindWifishieldType)
	ON_CBN_SELCHANGE(IDC_CMB_SOCKSTREAM_TYPE, &CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbSockstreamType)
END_MESSAGE_MAP()

int CDlgSetupOpenBciWifiShield::data2dlg()
{
	UpdateData(false);

	return true;
}


int CDlgSetupOpenBciWifiShield::dlg2data()
{
	return 0;
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifi()
{
	if (m_pWifiUtility) {
		m_pWifiUtility->findWifiAdaptor(&m_cmbWifiAdaptor);
		if (m_pWifiUtility->m_pWifiLan) {
			m_pWifiUtility->findWifiAdaptorNetwk(m_pWifiUtility->m_pWifiLan, &m_cmbWifiNetwork);
		} else {
			m_cmbWifiNetwork.ResetContent();
		}
	}


}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdaptor()
{
	int nT = m_cmbWifiAdaptor.GetCount();  
	int nC = m_cmbWifiAdaptor.GetCurSel();
	if ((nC != CB_ERR) && (nT >= 1)) {
		//if (m_pFaceBoardShim) {
		//	m_pFaceBoardShim->
		//}
		if (m_pWifiUtility) {
			m_pWifiUtility->m_pWifiLan->dwIndex = nC;
			m_pWifiUtility->findWifiAdaptorNetwk(m_pWifiUtility->m_pWifiLan, &m_cmbWifiNetwork);
		}
	}
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiNetwork()
{
	int nT = m_cmbWifiNetwork.GetCount();
	int nC = m_cmbWifiNetwork.GetCurSel();
	if ((nC != CB_ERR) && (nT >= 1)) {
		//if (m_pFaceBoardShim) {
		//	m_pFaceBoardShim->
		//}
		if ((m_pWifiUtility) && (m_pWifiUtility->m_pBsslist) ){
			m_pWifiUtility->m_pBsslist->dwIndex = nC;
 		}
	}
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAddressTcp()
{
	// TODO: Add your control notification handler code here
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAddressUdp()
{
	// TODO: Add your control notification handler code here
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiAddressTcp()
{
	if (m_pWifiUtility) {
		m_pWifiUtility->findWifiAddressTcp(CStringA(m_sNodeNameAll), CStringA(m_sServiceNameAll), &m_cmbAddressTcp);
	}

}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiAddressUdp()
{
	if (m_pWifiUtility) {
		m_pWifiUtility->findWifiAddressUdp(CStringA(m_sNodeNameAll), CStringA(m_sServiceNameAll), &m_cmbAddressUdp);
	}
}

//
//void CDlgSetupOpenBciWifiShield::OnEnChangeEditNtnodenameTcp()
//{
//	UpdateData();
//}
//
//
//void CDlgSetupOpenBciWifiShield::OnEnChangeEditNtservicenameTcp()
//{
//	UpdateData();
//
//}
//
//
//void CDlgSetupOpenBciWifiShield::OnEnChangeEditNtnodenameUdp()
//{
//	UpdateData();
//
//}
//
//
//void CDlgSetupOpenBciWifiShield::OnEnChangeEditNtservicenameUdp()
//{
//	UpdateData();
//
//}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintFlag()
{
	UpdateData();

	int nT = m_cmbNtwkAdrsHintFlag.GetCount();
	int nC = m_cmbNtwkAdrsHintFlag.GetCurSel();
	if ((nC > CB_ERR)&& (nC < MAX_NTADRS_FLAGNAME) && (nT >= 1) )
	{
		m_nIndexAdrsHintFlag = nC;
	}
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintFamily()
{
	UpdateData();

	int nT = m_cmbNtwkAdrsHintFamily.GetCount();
	int nC = m_cmbNtwkAdrsHintFamily.GetCurSel();
	if ((nC > CB_ERR) && (nC < MAX_NTADRS_FAMILNAME) && (nT >= 1)) {
		m_nIndexAdrsHintFamily = nC;
	}
}


BOOL CDlgSetupOpenBciWifiShield::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_cmbNtwkAdrsHintFlag.ResetContent();
	for (int i = 0; i < MAX_NTADRS_FLAGNAME; i++) {
		m_cmbNtwkAdrsHintFlag.AddString(CString(cmb2NtAdrsFlagName[i]));
	}
	m_cmbNtwkAdrsHintFlag.SetCurSel(m_nIndexAdrsHintFlag);

	m_cmbNtwkAdrsHintFamily.ResetContent();
	for (int i = 0; i < MAX_NTADRS_FAMILNAME; i++) {
		m_cmbNtwkAdrsHintFamily.AddString(cmb2NtAdrsFamilyName[i]);
	}
	m_cmbNtwkAdrsHintFamily.SetCurSel(m_nIndexAdrsHintFamily);

	m_cmbNtwkHintSocketType.ResetContent();
	for (int i = 0; i < MAX_NTADRS_SOCKTYPE; i++) {
		m_cmbNtwkHintSocketType.AddString(cmb2NtAdrsSocktypeName[i]);
	}
	m_cmbNtwkHintSocketType.SetCurSel(m_nIndexSocketType);

	m_cmbNtwkHintProtocol.ResetContent();
	for (int i = 0; i < MAX_NTADRS_PROTOCOL; i++) {
		m_cmbNtwkHintProtocol.AddString(cmb2NtAdrsProtocolName[i]);
	}
	m_cmbNtwkHintProtocol.SetCurSel(m_nIndexProtocol);

	m_cmbFindWifishieldType.ResetContent();
	for (int i = 0; i < MAX_FINDWIFISHIELD_TYPE; i++) {
		m_cmbFindWifishieldType.AddString(cmb2FindWifishieldType[i]);
	}
	m_cmbFindWifishieldType.SetCurSel(CMeBoardxjWifiOB::m_nFindWifiShieldType);
 
	m_cmbSockStreamType.ResetContent();
	for (int i = 0; i < MAX_STREAMSOCK_TYPE; i++) {
		m_cmbSockStreamType.AddString(cmb2StreamSockType[i]);
	}
	m_cmbSockStreamType.SetCurSel(CMeBoardxjWifiOB::m_nStreamAcqType);

	data2dlg();

	return TRUE;  

}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiAddressAll_old()
{
	UpdateData();

	if (m_pWifiUtility) {
		if (m_nIndexAdrsHintFlag >= MAX_NTADRS_FLAGNAME) m_nIndexAdrsHintFlag = MAX_NTADRS_FLAGNAME - 1;
		if (m_nIndexAdrsHintFlag < 0) m_nIndexAdrsHintFlag = 0;
		if (m_nIndexAdrsHintFamily >= MAX_NTADRS_FAMILNAME) m_nIndexAdrsHintFamily = MAX_NTADRS_FAMILNAME - 1;
		if (m_nIndexAdrsHintFamily < 0) m_nIndexAdrsHintFamily = 0;

		int nFlag = cmb2NtAdrsFlag[m_nIndexAdrsHintFlag];
		int nFamily = cmb2NtAdrsFamily[m_nIndexAdrsHintFamily];
		CString sServiceName;
		m_pWifiUtility->findWifiAddressAllx(CStringA(m_sNodeNameAll),CStringA(sServiceName), nFlag, nFamily, 0, &m_cmbAddressAll, m_sWifiInfo);
		//m_pWifiUtility->findWifiAddressAlls(CStringA(m_sNodeNameAll), CStringA(sServiceName), nFlag, nFamily, 0, &m_cmbAddressAll, m_sWifiInfo);

		// Find the longest string in the combo box.
		CString strText;
		CSize sz;
		UINT dxText = 0;
		CDC *pDCCombo = m_cmbAddressAll.GetDC();
		for (int i = 0; i < m_cmbAddressAll.GetCount(); i++) {
			m_cmbAddressAll.GetLBText(i, strText);
			sz = pDCCombo->GetTextExtent(strText);

			if (sz.cx > (LONG)dxText)
				dxText = sz.cx;
		}
		m_cmbAddressAll.ReleaseDC(pDCCombo);

		// Set the horizontal extent only if the current extent is not large enough.
		if (m_cmbAddressAll.GetHorizontalExtent() < dxText) {
			m_cmbAddressAll.SetHorizontalExtent(dxText);
			m_cmbAddressAll.SetDroppedWidth(dxText);
			//ASSERT(m_cmbAddressAll.GetHorizontalExtent() == dxText);
		}
		m_cmbAddressAll.SetCurSel(0);
	}

	UpdateData(false);

		//TEXTMETRIC  tm;
 	//	CDC*        pDC = m_cmbAddressAll.GetDC();
		//CFont*      pFont = m_cmbAddressAll.GetFont();
		//CFont* pOldFont = pDC->SelectObject(pFont);
		//int nHrzW = m_cmbAddressAll.GetHorizontalExtent();
		//pDC->GetTextMetrics(&tm);

		//int nT = m_cmbNtwkAdrsHintFamily.GetCount();
		//for (int c = 0; c < nT; c++) {
		//	m_cmbAddressAll.GetDlgItemTextW()
		//}

	
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiAddressAll()
{
	UpdateData();

	if (m_pWifiUtility) {
		if (m_nIndexAdrsHintFlag >= MAX_NTADRS_FLAGNAME) m_nIndexAdrsHintFlag = MAX_NTADRS_FLAGNAME - 1;
		if (m_nIndexAdrsHintFlag < 0) m_nIndexAdrsHintFlag = 0;
		if (m_nIndexAdrsHintFamily >= MAX_NTADRS_FAMILNAME) m_nIndexAdrsHintFamily = MAX_NTADRS_FAMILNAME - 1;
		if (m_nIndexAdrsHintFamily < 0) m_nIndexAdrsHintFamily = 0;
		if (m_nIndexSocketType >= MAX_NTADRS_SOCKTYPE) m_nIndexSocketType = MAX_NTADRS_SOCKTYPE - 1;
		if (m_nIndexSocketType < 0) m_nIndexSocketType = 0;
		if (m_nIndexProtocol >= MAX_NTADRS_PROTOCOL) m_nIndexProtocol = MAX_NTADRS_PROTOCOL - 1;
		if (m_nIndexProtocol < 0) m_nIndexProtocol = 0;

		struct addrinfo hints;
		ZeroMemory(&hints, sizeof(hints));
		hints.ai_flags = cmb2NtAdrsFlag[m_nIndexAdrsHintFlag];//nAdrsHintFlat;// AI_ALL;// AI_NUMERICHOST;	
		hints.ai_family = cmb2NtAdrsFamily[m_nIndexAdrsHintFamily];// nAdrsHintFamily;// AF_UNSPEC;
		hints.ai_socktype = cmb2NtAdrsSockType[m_nIndexSocketType];// SOCK_STREAM;
		hints.ai_protocol = cmb2NtAdrsProtocol[m_nIndexProtocol];
		m_pWifiUtility->findWifiAddressAllp(CStringA(m_sNodeNameAll),CStringA(m_sServiceNameAll),hints, &m_cmbAddressAll, m_sWifiInfo);
 		//m_pWifiUtility->findWifiAddressAllx(CStringA(m_sNodeNameAll),CStringA(sServiceName), nFlag, nFamily, 0, &m_cmbAddressAll, m_sWifiInfo);
		//m_pWifiUtility->findWifiAddressAlls(CStringA(m_sNodeNameAll), CStringA(sServiceName), nFlag, nFamily, 0, &m_cmbAddressAll, m_sWifiInfo);

		// Find the longest string in the combo box.
		CString strText;
		CSize sz;
		UINT dxText = 0;
		CDC *pDCCombo = m_cmbAddressAll.GetDC();
		for (int i = 0; i < m_cmbAddressAll.GetCount(); i++) {
			m_cmbAddressAll.GetLBText(i, strText);
			sz = pDCCombo->GetTextExtent(strText);

			if (sz.cx > (LONG)dxText)
				dxText = sz.cx;
		}
		m_cmbAddressAll.ReleaseDC(pDCCombo);

		// Set the horizontal extent only if the current extent is not large enough.
		if (m_cmbAddressAll.GetHorizontalExtent() < dxText) {
			m_cmbAddressAll.SetHorizontalExtent(dxText);
			m_cmbAddressAll.SetDroppedWidth(dxText);
			//ASSERT(m_cmbAddressAll.GetHorizontalExtent() == dxText);
		}
		m_cmbAddressAll.SetCurSel(0);
	}

	UpdateData(false);

		//TEXTMETRIC  tm;
 	//	CDC*        pDC = m_cmbAddressAll.GetDC();
		//CFont*      pFont = m_cmbAddressAll.GetFont();
		//CFont* pOldFont = pDC->SelectObject(pFont);
		//int nHrzW = m_cmbAddressAll.GetHorizontalExtent();
		//pDC->GetTextMetrics(&tm);

		//int nT = m_cmbNtwkAdrsHintFamily.GetCount();
		//for (int c = 0; c < nT; c++) {
		//	m_cmbAddressAll.GetDlgItemTextW()
		//}

	
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAddressAll()
{
	UpdateData();

	int nT = m_cmbAddressAll.GetCount();
	int nC = m_cmbAddressAll.GetCurSel();
	if ((nC > CB_ERR) && (nC < nT) && (nT >= 1)) {
		CString sSelect;
		m_cmbAddressAll.GetLBText(nC, sSelect);
		m_sWifiInfo += (_T("\n") + sSelect);
	}

	UpdateData(false);
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnListIpaddress()
{
	if (m_pWifiUtility) {
		m_pWifiUtility->listNtwkAdaptorInfox();
		//show results;
		m_pWifiUtility->m_ipAddresses.setCmb(m_cmbAddressAll);
 
		//m_pWifiUtility->listIpAddresses();
		//m_pWifiUtility->listNtwkAdaptorInfo(3);
	}
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnReset()
{
	UpdateData();
	m_sWifiInfo.Empty();
	UpdateData(false);
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnLocalIp()
{
	UpdateData();

	if (m_pWifiUtility) {
		if (m_nIndexAdrsHintFlag >= MAX_NTADRS_FLAGNAME) m_nIndexAdrsHintFlag = MAX_NTADRS_FLAGNAME - 1;
		if (m_nIndexAdrsHintFlag < 0) m_nIndexAdrsHintFlag = 0;
		if (m_nIndexAdrsHintFamily >= MAX_NTADRS_FAMILNAME) m_nIndexAdrsHintFamily = MAX_NTADRS_FAMILNAME - 1;
		if (m_nIndexAdrsHintFamily < 0) m_nIndexAdrsHintFamily = 0;

		int nFlag = cmb2NtAdrsFlag[m_nIndexAdrsHintFlag];
		int nFamily = cmb2NtAdrsFamily[m_nIndexAdrsHintFamily];
		CStringA sNode = "localhost",  sServic ="80";
		m_pWifiUtility->findWifiAddressAllx(sNode, sServic, 0, AF_INET, SOCK_STREAM, &m_cmbAddressAll, m_sWifiInfo);

		// Find the longest string in the combo box.
		CString strText;
		CSize sz;
		UINT dxText = 0;
		CDC *pDCCombo = m_cmbAddressAll.GetDC();
		for (int i = 0; i < m_cmbAddressAll.GetCount(); i++) {
			m_cmbAddressAll.GetLBText(i, strText);
			sz = pDCCombo->GetTextExtent(strText);

			if (sz.cx >(LONG)dxText)
				dxText = sz.cx;
		}
		m_cmbAddressAll.ReleaseDC(pDCCombo);

		// Set the horizontal extent only if the current extent is not large enough.
		if (m_cmbAddressAll.GetHorizontalExtent() < dxText) {
			m_cmbAddressAll.SetHorizontalExtent(dxText);
			m_cmbAddressAll.SetDroppedWidth(dxText);
			//ASSERT(m_cmbAddressAll.GetHorizontalExtent() == dxText);
		}
		m_cmbAddressAll.SetCurSel(0);

		//
	}
		UpdateData(false);
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintSocketType()
{
	UpdateData();

	int nT = m_cmbNtwkHintSocketType.GetCount();
	int nC = m_cmbNtwkHintSocketType.GetCurSel();
	if ((nC > CB_ERR) && (nC < MAX_NTADRS_SOCKTYPE) && (nT >= 1)) {
		m_nIndexSocketType = nC;
	}
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbWifiAdrsHintProtocol()
{
	UpdateData();

	int nT = m_cmbNtwkHintProtocol.GetCount();
	int nC = m_cmbNtwkHintProtocol.GetCurSel();
	if ((nC > CB_ERR) && (nC < MAX_NTADRS_PROTOCOL) && (nT >= 1)) {
		m_nIndexProtocol = nC;
	}
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnFindWifiShieldOpenbci()
{

	if (m_pFaceBoardShim) {
		CMeBoardxjWifiOBxj* pBd = m_pFaceBoardShim->getDevice(true);
		if (pBd) {
 			pBd->find_wifi_shield();
			//struct sockaddr_in *ipv4 = NULL;
			//struct sockaddr_in6 *ipv6 = NULL;
			//pBd->findIpAdrs4NodeName(OPENBCI_WIFI_IPADRES, ipv4, ipv6);
			//pBd->findIpAdrs4NodeName(OPENBCI_WIFI_IPADRESv4,ipv4, ipv6);

			//pBd->getHost4adress("127.0.0.1");
			//pBd->getHost4adress(OPENBCI_WIFI_IPADRESv4);
			//pBd->getHost4adress(OPENBCI_WIFI_IPADRES);
			//pBd->getServiByName(OPENBCI_WIFI_IPADRESv4);
			//pBd->getServiByName(OPENBCI_WIFI_IPADRES);
			//pBd->getServiByPort(OPENBCI_WIFI_IPADRESv4);
			//pBd->getServiByPort(OPENBCI_WIFI_IPADRES);
			//pBd->getServiByName("www.google.com");
			//pBd->getServiByPort("www.google.com");
		}
		m_pFaceBoardShim->detectDevices();
	}

	//if (!m_pMulticast) {
	//	m_pMulticast = new CMeMulticastxj();
	//}
	//if (m_pMulticast) {
	//	m_pMulticast->findWifiShieldOpenBcix();
	//	//m_pMulticast->ssdp();
	//	//m_pMulticast->findWifiShieldOpenBci();
	//	//m_pMulticast->winSocket();
	//	//m_pMulticast->multiCasetClientSpeaker(OPENBCI_WIFI_IPADRES, 0);
	//	//m_pMulticast->multiCasetClientSpeaker(OPENBCI_WIFI_IPADRES, 1900);
	//	//m_pMulticast->multicasetServerListener(IPV4_MULTICASET_ADRES, 0);
	//	//m_pMulticast->multicasetServerListener(OPENBCI_WIFI_IPADRES, 1900);

	//}
	//if (m_pWifiUtility) {
	//	CString sName, sIpAdrs;
	//	m_pWifiUtility->getNameInfo("www.google.com", 31199);
	//	m_pWifiUtility->getLocalHostNameIp(sName, sIpAdrs);
	//	m_pWifiUtility->connect2wifi("www.google.com");
	//}

	//if (!m_pSsdp) {
	//	m_pSsdp = new CMeSsdpServerxj();
	//}
	//if (m_pSsdp) {
	//	m_pSsdp->bindlisten2();
	//	m_pSsdp->listen2Connect();
	//	m_pSsdp->ssdp();

	//}

}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnPrepareSession()
{
	if (m_pFaceBoardShim) {
 		m_pFaceBoardShim->prepare_session();	
		//CMeBoardxjWifiOBxj* pBd = m_pFaceBoardShim->getDevice(true);
		//if (pBd) {
		//	pBd->prepare_sessionx();
		//	//pBd->prepare_session();

		//}

	}
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnStreamStart()
{
	if (m_pFaceBoardShim) {

		if (0 != m_uMonitorTimeID) KillTimer(m_uMonitorTimeID);
		m_uMonitorTimeID = SetTimer(MONITOR_OPENBCI_DEVICE, m_nMonitUpdateTime, NULL);
		CMeBoardxjWifiOBxj* pBoard = m_pFaceBoardShim->getDevice(false);
		if (pBoard) {
			pBoard->m_psDataReading = &m_sWifiInfo;
		}
		m_pFaceBoardShim->start_stream();// m_nAcqBufSize, NULL);
		//CMeBoardxjWifiOBxj* pBd = m_pFaceBoardShim->getDevice(true);
		//if (pBd) {
		//	pBd->start_stream(m_nAcqBufSize, NULL);
 	//	}
	}
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnStreamStop()
{
	if (m_pFaceBoardShim) {
		m_pFaceBoardShim->stop_stream();
		KillTimer(m_uMonitorTimeID);
 		CMeBoardxjWifiOBxj* pBoard = m_pFaceBoardShim->getDevice(false);
		if (pBoard) {
			pBoard->m_psDataReading = NULL;
		}
		m_sWifiInfo.Empty();
		UpdateData(false);
		//CMeBoardxjWifiOBxj* pBd = m_pFaceBoardShim->getDevice(true);
		//if (pBd) {
		//	pBd->stop_stream();
		//}
	}
}


void CDlgSetupOpenBciWifiShield::OnBnClickedBtnReleaseSession()
{
	if (m_pFaceBoardShim) {
		m_pFaceBoardShim->release_session();
		//	CMeBoardxjWifiOBxj* pBd = m_pFaceBoardShim->getDevice(true);
		//if (pBd) {
		//	pBd->release_session();
		//}
	}
 }


void CDlgSetupOpenBciWifiShield::OnEnChangeRicheditInfo()
{
	this->UpdateData();
}


void CDlgSetupOpenBciWifiShield::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent) {
		case  MONITOR_OPENBCI_DEVICE:
			if ((IsWindowVisible()) && (m_pFaceBoardShim)) {
				CMeBoardxjWifiOBxj* pBoard = m_pFaceBoardShim->getDevice(false);
				if (pBoard) {
					if (pBoard->m_bKeepAlive) {
						//m_sWifiInfo = pBoard->m_sEegDataReading;
						//pBoard->m_sEegDataReading.Empty();
						UpdateData(false);
					}

				}
			}
			return;
			break;
		default:
			;
	}
	CDialogEx::OnTimer(nIDEvent);
}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbFindWifishieldType()
{
	UpdateData();

	int nT = m_cmbFindWifishieldType.GetCount();
	int nC = m_cmbFindWifishieldType.GetCurSel();
	if ((nC > CB_ERR) && (nC < MAX_FINDWIFISHIELD_TYPE) && (nT >= 1)) {
		CMeBoardxjWifiOB::m_nFindWifiShieldType = nC;
	}

}


void CDlgSetupOpenBciWifiShield::OnCbnSelchangeCmbSockstreamType()
{
	UpdateData();

	int nT = m_cmbSockStreamType.GetCount();
	int nC = m_cmbSockStreamType.GetCurSel();
	if ((nC > CB_ERR) && (nC < MAX_STREAMSOCK_TYPE) && (nT >= 1)) {
		CMeBoardxjWifiOB::m_nStreamAcqType = nC;
	}
}
