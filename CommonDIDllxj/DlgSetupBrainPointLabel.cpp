// DlgSetupBrainPointLabel.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSetupBrainPointLabel.h"
#include "afxdialogex.h"


// CDlgSetupBrainPointLabel dialog

IMPLEMENT_DYNAMIC(CDlgSetupBrainPointLabel, CDialogEx)

CDlgSetupBrainPointLabel::CDlgSetupBrainPointLabel(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSetupBrainPointLabel::IDD, pParent)
	, m_pBrainRegion09File(NULL)
	, m_dPointX(0)
	, m_dPointY(0)
	, m_dPointZ(0)
	, m_dRange(10)
	, m_sLabel(_T(""))
	, m_nBrainRegion(BRAIN_REGION_ANY)
	, m_nBrainArea(0)
	, m_nBrainPointID(0)
{
	m_listBal.m_pDlgParent = this;

}

CDlgSetupBrainPointLabel::~CDlgSetupBrainPointLabel()
{
}

void CDlgSetupBrainPointLabel::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_BRAIN_AREA_POINTS, m_listBal);
	DDX_Control(pDX, IDC_CMB_BRAIN_REGION, m_cmbBrainRegion);
	DDX_Control(pDX, IDC_CMB_BRAIN_AREA, m_cmbBrainArea);
	DDX_Text(pDX, IDC_EDIT_BRAIN_POINT_X, m_dPointX);
	DDX_Text(pDX, IDC_EDIT_BRAIN_POINT_Y, m_dPointY);
	DDX_Text(pDX, IDC_EDIT_BRAIN_POINT_Z, m_dPointZ);
	DDX_Text(pDX, IDC_EDIT_BRAIN_POINT_RANGE, m_dRange);
	DDX_Text(pDX, IDC_EDIT_NAME, m_sLabel);
	DDX_Text(pDX, IDC_EDIT_BRAIN_POINT_ID, m_nBrainPointID);
}


BEGIN_MESSAGE_MAP(CDlgSetupBrainPointLabel, CDialogEx)
	ON_CBN_SELCHANGE(IDC_CMB_BRAIN_REGION, &CDlgSetupBrainPointLabel::OnCbnSelchangeCmbBrainRegion)
	ON_CBN_SELCHANGE(IDC_CMB_BRAIN_AREA, &CDlgSetupBrainPointLabel::OnCbnSelchangeCmbBrainArea)
	ON_BN_CLICKED(IDC_BTN_ADD_POINT_LABEL, &CDlgSetupBrainPointLabel::OnBnClickedBtnAddPointLabel)
	ON_BN_CLICKED(IDOK, &CDlgSetupBrainPointLabel::OnBnClickedOk)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_BRAIN_AREA_POINTS, &CDlgSetupBrainPointLabel::OnLvnItemchangedListBrainAreaPoints)
	ON_BN_CLICKED(IDC_BTN_SAVE_BRAIN_AREA_LABEL, &CDlgSetupBrainPointLabel::OnBnClickedBtnSaveBrainAreaLabel)
	ON_BN_CLICKED(IDC_BTN_OPEN_BRAIN_AREA_LABEL, &CDlgSetupBrainPointLabel::OnBnClickedBtnOpenBrainAreaLabel)
	ON_BN_CLICKED(IDC_BTN_GET_POINT4MSI, &CDlgSetupBrainPointLabel::OnBnClickedBtnGetPoint4msi)
	ON_BN_CLICKED(IDC_BTN_DELETE_POINT_LABEL, &CDlgSetupBrainPointLabel::OnBnClickedBtnDeletePointLabel)
	ON_BN_CLICKED(IDC_BTN_BRAIN_AREA_LABEL_APPLYS, &CDlgSetupBrainPointLabel::OnBnClickedBtnBrainAreaLabelApplys)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CDlgSetupBrainPointLabel message handlers


int CDlgSetupBrainPointLabel::data2dlg()
{
	this->m_listBal.updateListBalFileItem();

	this->UpdateData(false);
	return true;
}


int CDlgSetupBrainPointLabel::dlg2data()
{
	return 0;
}


void CDlgSetupBrainPointLabel::OnCbnSelchangeCmbBrainRegion()
{
	CWaitCursor wc;
	if (this->IsWindowVisible()) {
		this->UpdateData();
	}
 
	//do data analysis according to the selection;
	int nCount = this->m_cmbBrainRegion.GetCount();  if (nCount <= 0) return;
	m_nBrainRegion = m_cmbBrainRegion.GetCurSel();
	if (CB_ERR == m_nBrainRegion) {
		m_nBrainRegion = BRAIN_REGION_ANY;
	}
	if ((m_nBrainRegion < 0) || (m_nBrainRegion >BRAIN_REGION_MIDBRAIN)) {
		m_nBrainRegion = BRAIN_REGION_ANY;
	}
	  

	this->UpdateData(false);
}


void CDlgSetupBrainPointLabel::OnCbnSelchangeCmbBrainArea()
{
	CWaitCursor wc;
	if (this->IsWindowVisible()) {
		this->UpdateData();
	}

	//do data analysis according to the selection;
	int nCount = this->m_cmbBrainArea.GetCount();  if (nCount <= 0) return;
	m_nBrainArea = m_cmbBrainArea.GetCurSel();
	if (CB_ERR == m_nBrainArea) {
		m_nBrainArea = 0;
	}
	if ((m_nBrainArea < 0) || (m_nBrainArea >MAX_BRAIN_AREA_LABEL)) {
		m_nBrainArea = 0;
	}


	this->UpdateData(false);
}


void CDlgSetupBrainPointLabel::OnBnClickedBtnAddPointLabel()
{
	UpdateData();
	if (m_pBrainRegion09File) {
		ME_BRAIN_POINT_LABEL* pPl = new ME_BRAIN_POINT_LABEL();
		if (!pPl) return;
		pPl->nBrainRegion = m_nBrainRegion;
		pPl->nBrainArea = m_nBrainArea;
		pPl->dPoint[0] = m_dPointX;
		pPl->dPoint[1] = m_dPointY;
		pPl->dPoint[2] = m_dPointZ;
		pPl->nIndex = m_nBrainPointID;
		pPl->sName = m_sLabel;
		m_pBrainRegion09File->m_paBrnPtLb.Add(pPl);
		m_listBal.updateListBalFileItem();
 	}
   
}


void CDlgSetupBrainPointLabel::OnBnClickedOk()
{
	this->UpdateData();

 	CDialogEx::OnOK();
}


void CDlgSetupBrainPointLabel::OnLvnItemchangedListBrainAreaPoints(NMHDR *pNMHDR, LRESULT *pResult)
{
 	this->UpdateData();

	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	int i = this->m_listBal.findCtfBalFile(pNMLV->iItem);
	if (m_listBal.m_pBrainRegionFile) {
		if ((-1 == i) || (i >= m_listBal.m_pBrainRegionFile->m_paBrnPtLb.GetSize())) return;
		ME_BRAIN_POINT_LABEL* pPl = (ME_BRAIN_POINT_LABEL*)m_listBal.m_pBrainRegionFile->m_paBrnPtLb.GetAt(i);
		if (pPl) {
			m_cmbBrainRegion.SetCurSel(pPl->nBrainRegion);
			m_cmbBrainArea.SetCurSel(pPl->nBrainArea);
			m_nBrainRegion = pPl->nBrainRegion;
			m_nBrainArea = pPl->nBrainArea;
			m_dPointX = pPl->dPoint[0];
			m_dPointY = pPl->dPoint[1];
			m_dPointZ = pPl->dPoint[2];
			m_dRange = pPl->dPoint[3];
			m_nBrainPointID = pPl->nIndex;
			m_sLabel = pPl->sName;
		}
		m_listBal.m_pBrainRegionFile->m_nPtSelect = i;
	}

	this->UpdateData(false);


	*pResult = 0;
    
}


BOOL CDlgSetupBrainPointLabel::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	this->SetIcon(::AfxGetApp()->LoadIconW(IDICN_SAMFILE_SHOW), true);

	//define report style;
	long  lStyle, lStyleOld;
	lStyle = LVS_REPORT | LVS_ALIGNLEFT;
	lStyleOld = GetWindowLong(this->m_listBal.m_hWnd, GWL_STYLE);
	lStyleOld &= ~(LVS_TYPEMASK);  // turn off all the style (view mode) bits
	lStyleOld |= lStyle;           // Set the new style for the control
	SetWindowLong(this->m_listBal.m_hWnd, GWL_STYLE, lStyleOld);
	m_listBal.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT | LVS_EX_TWOCLICKACTIVATE);
	//initialization icon;
	this->m_listBal.initBalFileListCtlIcon();
 

	m_cmbBrainRegion.ResetContent();
	m_cmbBrainRegion.AddString(_T("Brain Region"));
	m_cmbBrainRegion.AddString(_T("Left Frontal"));
	m_cmbBrainRegion.AddString(_T("Right Frontal"));
	m_cmbBrainRegion.AddString(_T("Left Temporal"));
	m_cmbBrainRegion.AddString(_T("Right Temporal"));
	m_cmbBrainRegion.AddString(_T("Left Parietal"));
	m_cmbBrainRegion.AddString(_T("Right Parietal"));
	m_cmbBrainRegion.AddString(_T("Left Occipital"));
	m_cmbBrainRegion.AddString(_T("Right Occipital"));
	m_cmbBrainRegion.AddString(_T("Left Insular"));
	m_cmbBrainRegion.AddString(_T("Right Insular"));
	m_cmbBrainRegion.AddString(_T("Cerebellum"));
	m_cmbBrainRegion.AddString(_T("Diencephalon"));
	m_cmbBrainRegion.AddString(_T("Midbrain"));
	m_cmbBrainRegion.SetCurSel(m_nBrainRegion);

	m_cmbBrainArea.ResetContent();
	for (int i = 0; i < MAX_BRAIN_AREA_LABEL; i++) {
		m_cmbBrainArea.AddString(m_pBrainRegion09File->getLabel4BrainArea(i));
	}
	m_cmbBrainArea.SetCurSel(m_nBrainArea);

	this->UpdateData(false);

	return TRUE;   
}


void CDlgSetupBrainPointLabel::OnBnClickedBtnSaveBrainAreaLabel()
{
	if (m_listBal.m_pBrainRegionFile) {
		m_listBal.m_pBrainRegionFile->saveBrainPointLabel();
	}
}


void CDlgSetupBrainPointLabel::OnBnClickedBtnOpenBrainAreaLabel()
{
	if (m_listBal.m_pBrainRegionFile) {
		m_listBal.m_pBrainRegionFile->openBrainPointLabel();
		m_listBal.updateListBalFileItem();
	}
}


void CDlgSetupBrainPointLabel::OnBnClickedBtnGetPoint4msi()
{
	UpdateData();
	if (m_pBrainRegion09File) {
		if (m_pBrainRegion09File->m_dMsiSlt[0]) {
			m_dPointX = (*m_pBrainRegion09File->m_dMsiSlt[0]);
		}
		if (m_pBrainRegion09File->m_dMsiSlt[1]) {
			m_dPointY = (*m_pBrainRegion09File->m_dMsiSlt[1]);
		}
		if (m_pBrainRegion09File->m_dMsiSlt[0]) {
			m_dPointZ = (*m_pBrainRegion09File->m_dMsiSlt[2]);
		}
	}
	UpdateData(false);

}


void CDlgSetupBrainPointLabel::OnBnClickedBtnDeletePointLabel()
{
	UpdateData();
	if (m_pBrainRegion09File) {
		if ((m_pBrainRegion09File->m_nPtSelect >= 0) &&
			(m_pBrainRegion09File->m_nPtSelect < m_pBrainRegion09File->m_paBrnPtLb.GetSize())) {

			ME_BRAIN_POINT_LABEL* pPl = (ME_BRAIN_POINT_LABEL*)m_pBrainRegion09File->m_paBrnPtLb.GetAt(m_pBrainRegion09File->m_nPtSelect);
			if (pPl) delete pPl;
			pPl = NULL;

			m_pBrainRegion09File->m_paBrnPtLb.RemoveAt(m_pBrainRegion09File->m_nPtSelect);

			if ((m_pBrainRegion09File->m_nPtSelect >= m_pBrainRegion09File->m_paBrnPtLb.GetSize())) {
				m_pBrainRegion09File->m_nPtSelect = m_pBrainRegion09File->m_paBrnPtLb.GetSize() - 1;
			}

			m_listBal.updateListBalFileItem();
		}
	}
}


void CDlgSetupBrainPointLabel::OnBnClickedBtnBrainAreaLabelApplys()
{
	this->UpdateData();

	ME_BRAIN_POINT_LABEL* pPl = (ME_BRAIN_POINT_LABEL*)m_listBal.m_pBrainRegionFile->getBrainPtLabel(-1);
 	if (pPl) {
		pPl->nBrainRegion = m_nBrainRegion;
		pPl->nBrainArea = m_nBrainArea;
		pPl->dPoint[0] = m_dPointX;
		pPl->dPoint[1] = m_dPointY;
		pPl->dPoint[2] = m_dPointZ;
		pPl->dPoint[3] = m_dRange;
		pPl->nIndex = m_nBrainPointID;
		pPl->sName = m_sLabel;
	}
	m_listBal.updateListBalFileItem();

	UpdateData(false);
}


void CDlgSetupBrainPointLabel::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (this->m_listBal.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_listBal.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listBal.SetWindowPlacement(&wp);
	}

}
