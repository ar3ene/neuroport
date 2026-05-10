// DlgSoftwareActive.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSoftwareActive.h"
#include "afxdialogex.h"


// CDlgSoftwareActive dialog

IMPLEMENT_DYNAMIC(CDlgSoftwareActive, CDialogEx)

CDlgSoftwareActive::CDlgSoftwareActive(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSoftwareActive::IDD, pParent)
	, m_pSoftwareCheck06Mail(NULL)
	, m_sCpuProductID(_T(""))
	, m_sActCpuKey(_T(""))
	, m_bActiveProduct(false)
{

	AfxInitRichEdit2();
}

CDlgSoftwareActive::~CDlgSoftwareActive()
{
}

void CDlgSoftwareActive::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_RICHEDIT_PRODUCT_UID, m_sCpuProductID);
	DDX_Text(pDX, IDC_RICHEDIT_ACTIVATING_KEYS, m_sActCpuKey);
}


BEGIN_MESSAGE_MAP(CDlgSoftwareActive, CDialogEx)
	ON_BN_CLICKED(IDC_MFCLINK_EMAIL_PRODUCT_ID, &CDlgSoftwareActive::OnBnClickedMfclinkEmailProductId)
	ON_BN_CLICKED(IDOK, &CDlgSoftwareActive::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_SEND_PRODUCT_ID4KEY, &CDlgSoftwareActive::OnBnClickedBtnSendProductId4key)
	ON_BN_CLICKED(IDC_BTN_SEND_CHECK_ACTIVE, &CDlgSoftwareActive::OnBnClickedBtnSendCheckActive)
	ON_EN_CHANGE(IDC_RICHEDIT_PRODUCT_UID, &CDlgSoftwareActive::OnEnChangeRicheditProductUid)
END_MESSAGE_MAP()


BOOL CDlgSoftwareActive::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(AfxGetApp()->LoadIconW(IDI_ICON_ACTIVATION_KEY), true);

	if (m_pSoftwareCheck06Mail){
		m_sCpuProductID = m_pSoftwareCheck06Mail->getCpuPrdCode2LockString();
	}

	this->UpdateData(false);

	return TRUE;
}


void CDlgSoftwareActive::OnBnClickedMfclinkEmailProductId()
{
	CString s;
	s.Format(_T("mailto:BrainX@live.com&subject=anysubject &body=This is the product ID; please send me the active key"));
	ShellExecute(GetSafeHwnd(),
		_T("open"),
		s,
		NULL, NULL, SW_SHOWDEFAULT);

}


void CDlgSoftwareActive::OnBnClickedOk()
{
	this->UpdateData(false);

 	CDialogEx::OnOK();
}


void CDlgSoftwareActive::OnBnClickedBtnSendProductId4key()
{
	CString s;
	s.Format(_T("mailto:BrainX@live.com&subject=%s &body=This is the product ID; please send me the active key"), m_sCpuProductID);
	ShellExecute(GetSafeHwnd(),
		_T("open"),
		s,
		NULL, NULL, SW_SHOWDEFAULT);

}



void CDlgSoftwareActive::OnBnClickedBtnSendCheckActive()
{
	UpdateData();

	if (m_pSoftwareCheck06Mail){
		if (m_pSoftwareCheck06Mail->checkActCpuKeyString2CPU_ID(m_sActCpuKey, false)) {
			m_bActiveProduct = true;
			::AfxMessageBox(_T("Activation is successful!"));
		}
		else{
			m_bActiveProduct = false;
			::AfxMessageBox(_T("Activation failed!"));
		}
	}

}


void CDlgSoftwareActive::OnEnChangeRicheditProductUid()
{
	
}
