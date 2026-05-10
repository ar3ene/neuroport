// DlgMeWifiSettings.cpp : implementation file
//

#include "stdafx.h"
#include "DlgMeWifiSettings.h"
#include "afxdialogex.h"


// CDlgMeWifiSettings dialog

IMPLEMENT_DYNAMIC(CDlgMeWifiSettings, CDialogEx)

CDlgMeWifiSettings::CDlgMeWifiSettings(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgMeWifiSettings::IDD, pParent)
	, m_pMeWifiSet(NULL)
{

}

CDlgMeWifiSettings::~CDlgMeWifiSettings()
{
}

void CDlgMeWifiSettings::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_NW, m_listBxWifi);
}


BEGIN_MESSAGE_MAP(CDlgMeWifiSettings, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_GET_INFO, &CDlgMeWifiSettings::OnBnClickedBtnGetInfo)
END_MESSAGE_MAP()


// CDlgMeWifiSettings message handlers


int CDlgMeWifiSettings::data2dlg()
{
	HWND hWnd = GetSafeHwnd();
	//CWirelessHelper objHelper;
	//CWirelessSettings wifi;
	if ((m_pWuHelp) && (m_pMeWifiSet)) {
		m_pWuHelp->Get_Wireless_Info(*m_pMeWifiSet);
		if (m_pMeWifiSet->Get_Connected() == false) {
			SetDlgItemText(IDC_PROFILE, _T("No Wireless Network Detected ! "));
			//Static_SetText(GetDlgItem(hWnd, IDC_PROFILE), L"No Wireless Network Detected ! ");
			return (TRUE);
		}
		SetDlgItemText( IDC_PROFILE, CString(m_pMeWifiSet->Get_Profile().c_str()));
		SetDlgItemText(IDC_SSID, m_pMeWifiSet->Get_SSID().c_str());
		SetDlgItemText(IDC_SIGNAL, std::to_wstring(m_pMeWifiSet->Get_Strength()).c_str());
		SetDlgItemText(IDC_TYPE, m_pMeWifiSet->Get_Type().c_str());
		SetDlgItemText(IDC_SECURITY, m_pMeWifiSet->Get_Security().c_str());
		SetDlgItemText(IDC_PWD, m_pMeWifiSet->Get_Password().c_str());

		std::vector<std::wstring> networks = m_pMeWifiSet->Get_Available_NW();

		m_listBxWifi.ResetContent();
		for (auto i = networks.begin(); i != networks.end(); i++) {
			m_listBxWifi.AddString(i->c_str());	//ListBox_AddString(GetDlgItem(hWnd, IDC_LIST_NW), i->c_str());
		}
	}


	return(TRUE);
}


void CDlgMeWifiSettings::OnBnClickedBtnGetInfo()
{
	UpdateData();
	data2dlg();
	UpdateData(false);
}
