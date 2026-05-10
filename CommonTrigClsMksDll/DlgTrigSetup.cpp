// DlgTrigSetup.cpp : implementation file
//

#include "stdafx.h"
//#include "	\ add additional includes here"
#include "DlgTrigSetup.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTrigSetup dialog


CDlgTrigSetup::CDlgTrigSetup(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTrigSetup::IDD, pParent)
	, m_pTrigSP(NULL)
	, m_dThreshold(1.0)
	, m_sNameBsc(_T("ScanTrig"))
{
	//{{AFX_DATA_INIT(CDlgTrigSetup)
	m_sTrigName = _T("ScnTrg");
	m_nTrigValue = 0;
	m_sTrigComment = _T("Non");
	//}}AFX_DATA_INIT
	::AfxInitRichEdit();
	this->m_pTrigparmxj = NULL;
}


void CDlgTrigSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_EDIT_TRIG_NAME, m_sTrigName);
	DDX_Text(pDX, IDC_EDIT_TRIG_VALUE, m_nTrigValue);
	DDX_Text(pDX, IDC_RICHEDIT_TRIG_COMMENTS, m_sTrigComment);
	DDX_Control(pDX, IDC_COMBO_SCAN_TYPE, m_cbScanType);
	DDX_Control(pDX, IDC_COMBO_TRIG_POINT_TYPE, m_cbPulseType);
	DDX_Text(pDX, IDC_EDIT_TRIG_THRESHOLD, m_dThreshold);
	DDX_Text(pDX, IDC_EDIT_TRIG_NAME_BASIC, m_sNameBsc);
}


BEGIN_MESSAGE_MAP(CDlgTrigSetup, CDialog)
	//{{AFX_MSG_MAP(CDlgTrigSetup)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, &CDlgTrigSetup::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_SCAN_TYPE, &CDlgTrigSetup::OnCbnSelchangeComboScanType)
	ON_CBN_SELCHANGE(IDC_COMBO_TRIG_POINT_TYPE, &CDlgTrigSetup::OnCbnSelchangeComboTrigPointType)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTrigSetup message handlers

BOOL CDlgTrigSetup::OnInitDialog() 
{
	CDialog::OnInitDialog();

	this->m_cbScanType.ResetContent();
	this->m_cbScanType.AddString(_T("Basic"));
	this->m_cbScanType.AddString(_T("DC Off"));
	this->m_cbScanType.AddString(_T("Abs Mini"));
	this->m_cbScanType.AddString(_T("Abs Mean"));
	this->m_cbScanType.SetCurSel(TRIG_SCAN_DC_OFF);

	this->m_cbPulseType.ResetContent();
	this->m_cbPulseType.AddString(_T("Pulse Begin"));
	this->m_cbPulseType.AddString(_T("Pulse Peak"));
	this->m_cbPulseType.AddString(_T("Pulse End"));
	this->m_cbPulseType.SetCurSel(TRIG_PULSE_BEGIN);

	if(this->m_pTrigSP){
		this->m_cbScanType.SetCurSel(this->m_pTrigSP->nScanType);
		this->m_cbPulseType.SetCurSel(this->m_pTrigSP->nTrigPulseType);
		this->m_dThreshold = this->m_pTrigSP->dThreshold;
		this->m_sNameBsc = this->m_pTrigSP->sNameBasic;
	}
	
	if(this->m_pTrigparmxj){
		this->m_nTrigValue = this->m_pTrigparmxj->m_nValue;
		this->m_sTrigComment = this->m_pTrigparmxj->m_sComment;
		this->m_sTrigName = this->m_pTrigparmxj->m_sName;
	}


	this->UpdateData(false);
	return TRUE;  

}

void CDlgTrigSetup::OnOK() 
{
	this->UpdateData();
	if(this->m_pTrigSP){
		this->m_pTrigSP->dThreshold = this->m_dThreshold;
		this->m_pTrigSP->sNameBasic = this->m_sNameBsc;
	}

 	if(this->m_pTrigparmxj){
		this->m_pTrigparmxj->m_sComment = this->m_sTrigComment;
		this->m_pTrigparmxj->m_sName = this->m_sTrigName;
	}
	CDialog::OnOK();
}


void CDlgTrigSetup::OnBnClickedOk()
{
  	this->UpdateData();
	if(this->m_pTrigSP){
		this->m_pTrigSP->dThreshold = this->m_dThreshold;
		this->m_pTrigSP->sNameBasic = this->m_sNameBsc;
	}

 	if(this->m_pTrigparmxj){
		this->m_pTrigparmxj->m_sComment = this->m_sTrigComment;
		this->m_pTrigparmxj->m_sName = this->m_sTrigName;
	}

	CDialog::OnOK();
}


void CDlgTrigSetup::OnCbnSelchangeComboScanType()
{
	int index = this->m_cbScanType.GetCurSel();
	if(CB_ERR == index) return;

	if(this->m_pTrigSP){
		this->m_pTrigSP->nScanType= index;
	}
}


void CDlgTrigSetup::OnCbnSelchangeComboTrigPointType()
{
	int index = this->m_cbPulseType.GetCurSel();
	if(CB_ERR == index) return;

	if(this->m_pTrigSP){
		this->m_pTrigSP->nTrigPulseType= index;
	}
}
