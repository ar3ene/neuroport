// DlgDigitPointEditor.cpp : implementation file
//

#include "stdafx.h"
#include "DlgDigitPointEditor.h"


// CDlgDigitPointEditor dialog

IMPLEMENT_DYNAMIC(CDlgDigitPointEditor, CDialog)
CDlgDigitPointEditor::CDlgDigitPointEditor(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitPointEditor::IDD, pParent)
	, m_nEditID(0)
	, m_dLocationX(0)
	, m_dLocationY(0)
	, m_dLocationZ(0)
	, m_dOrientationX(0)
	, m_dOrientationY(0)
	, m_dOrientationZ(0)
	, m_bShow(FALSE)
	, m_sLabel(_T(""))
	, m_pListDigitDataxj(NULL)
	, m_pnCurrentPt(NULL)
{
	this->m_pDigitPtxj = NULL;
}

CDlgDigitPointEditor::~CDlgDigitPointEditor()
{
}

void CDlgDigitPointEditor::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_PSN_X, m_dLocationX);
	DDX_Text(pDX, IDC_EDIT_PSN_Y, m_dLocationY);
	DDX_Text(pDX, IDC_EDIT_PSN_Z, m_dLocationZ);
	DDX_Text(pDX, IDC_EDIT_ORNTN_X, m_dOrientationX);
	DDX_Text(pDX, IDC_EDIT_ORNTN_Y, m_dOrientationY);
	DDX_Text(pDX, IDC_EDIT_ORNTN_Z, m_dOrientationZ);
	DDX_Check(pDX, IDC_CK_DIGIT_POINT_SHOW, m_bShow);
	DDX_Text(pDX, IDC_EDIT_DIGIT_POINT_LABEL, m_sLabel);
}


BEGIN_MESSAGE_MAP(CDlgDigitPointEditor, CDialog)
	ON_BN_CLICKED(IDC_BTN_DIGIT_POINT_EDITOR_APPLY, OnBnClickedBtnDigitPointEditorApply)
	ON_BN_CLICKED(IDC_BTN_DIGIT_POINT_EDITOR_UPDATE, OnBnClickedBtnDigitPointEditorUpdate)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgDigitPointEditor message handlers

int CDlgDigitPointEditor::_data2dlg(void)
{
	if((this->m_pListDigitDataxj) && (this->m_pListDigitDataxj->m_pDigitPtxj) && (this->m_pnCurrentPt)) {
		CDigitPtxj* pDP = &this->m_pListDigitDataxj->m_pDigitPtxj[*m_pnCurrentPt];
		if(!pDP) return false;
		this->m_dLocationX = pDP->m_ptA.m_fLX;
		this->m_dLocationY = pDP->m_ptA.m_fLY;
		this->m_dLocationZ = pDP->m_ptA.m_fLZ;
		this->m_dOrientationX = pDP->m_ptA.m_fRX;
		this->m_dOrientationY = pDP->m_ptA.m_fRY;
		this->m_dOrientationZ = pDP->m_ptA.m_fRZ;
		this->m_bShow = pDP->m_bShow;
		this->m_sLabel =  pDP->m_sLabel;
		this->UpdateData(false);
		return true;
	}

	return false;
}

int CDlgDigitPointEditor::_dlg2data(void)
{
	if((this->m_pListDigitDataxj) && (this->m_pListDigitDataxj->m_pDigitPtxj) && (this->m_pnCurrentPt)) {
		this->UpdateData();
		CDigitPtxj* pDP = &this->m_pListDigitDataxj->m_pDigitPtxj[*m_pnCurrentPt];
		if(!pDP) return false;
		pDP->m_ptA.m_fLX = this->m_dLocationX;
		pDP->m_ptA.m_fLY = this->m_dLocationY;
		pDP->m_ptA.m_fLZ = this->m_dLocationZ; 
		pDP->m_ptA.m_fRX = this->m_dOrientationX; 
		pDP->m_ptA.m_fRY = this->m_dOrientationY;
		pDP->m_ptA.m_fRZ = this->m_dOrientationZ;
		pDP->m_bShow = this->m_bShow;
		pDP->m_sLabel = this->m_sLabel;
		return true;
	}

	return false;
}

void CDlgDigitPointEditor::OnBnClickedBtnDigitPointEditorApply()
{
	this->_dlg2data();
	if(this->m_pListDigitDataxj){
		this->m_pListDigitDataxj->upDateAllDigitPts();
	}
}

void CDlgDigitPointEditor::OnBnClickedBtnDigitPointEditorUpdate()
{
	this->_data2dlg();
}

void CDlgDigitPointEditor::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	OnOK();
}
