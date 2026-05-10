// DlgSnsElectrodGeom.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSnsElectrodGeom.h"
#include "afxdialogex.h"


// CDlgSnsElectrodGeom dialog

IMPLEMENT_DYNAMIC(CDlgSnsElectrodGeom, CDialogEx)

CDlgSnsElectrodGeom::CDlgSnsElectrodGeom(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSnsElectrodGeom::IDD, pParent)
	, m_sEegChnlName(_T("Electrode"))
	, m_dElectrodePosX(0)
	, m_dElectrodePosY(0)
	, m_dElectrodePosZ(0)
	, m_dElectrodeOrnX(0)
	, m_dElectrodeOrnY(0)
	, m_dElectrodeOrnZ(0)
	, m_pElectrode(NULL)
	, m_nEegType(0)
	
{
	m_pViewer = NULL;

}

CDlgSnsElectrodGeom::~CDlgSnsElectrodGeom()
{
}

void CDlgSnsElectrodGeom::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_ELECTROD_TYPE_SELECT, m_cmbEegChnlType);
	DDX_Text(pDX, IDC_EDIT_ELECTRODE_NAME, m_sEegChnlName);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNX, m_dElectrodePosX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNY, m_dElectrodePosY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNZ, m_dElectrodePosZ);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRX, m_dElectrodeOrnX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRY, m_dElectrodeOrnY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRZ, m_dElectrodeOrnZ);
 
}


BEGIN_MESSAGE_MAP(CDlgSnsElectrodGeom, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDlgSnsElectrodGeom::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_ELECTROD_TYPE_SELECT, &CDlgSnsElectrodGeom::OnCbnSelchangeComboElectrodTypeSelect)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO_DATA, &CDlgSnsElectrodGeom::OnBnClickedBtnApplyToData)
	ON_BN_CLICKED(IDC_BTN_UPDATE, &CDlgSnsElectrodGeom::OnBnClickedBtnUpdate)

END_MESSAGE_MAP()


// CDlgSnsElectrodGeom message handlers

void CDlgSnsElectrodGeom::OnBnClickedOk()
{
	this->UpdateData();

	this->_dlg2data();

	CDialog::OnOK();
}


int CDlgSnsElectrodGeom::_data2dlg()
{
	if (m_pElectrode) {

		this->m_dElectrodePosX = m_pElectrode->m_dPos4[0];
		this->m_dElectrodePosY = m_pElectrode->m_dPos4[1];
		this->m_dElectrodePosZ = m_pElectrode->m_dPos4[2];

		this->m_dElectrodeOrnX = m_pElectrode->m_dOrn4[0];
		this->m_dElectrodeOrnY = m_pElectrode->m_dOrn4[1];
		this->m_dElectrodeOrnZ = m_pElectrode->m_dOrn4[2];

	} 


	this->UpdateData(false);

	return true;

}


int CDlgSnsElectrodGeom::_dlg2data()
{
	this->UpdateData();

	if (!m_pElectrode) return false;

	m_pElectrode->m_sGivenName =  this->m_sEegChnlName;

	m_pElectrode->m_dPos4[0] = this->m_dElectrodePosX;
	m_pElectrode->m_dPos4[1] = this->m_dElectrodePosY;
	m_pElectrode->m_dPos4[2] = this->m_dElectrodePosZ;

	m_pElectrode->m_dOrn4[0] = this->m_dElectrodeOrnX;
	m_pElectrode->m_dOrn4[1] = this->m_dElectrodeOrnY;
	m_pElectrode->m_dOrn4[2] = this->m_dElectrodeOrnZ;

	this->UpdateData(false);

	return true;
}


void CDlgSnsElectrodGeom::OnCbnSelchangeComboElectrodTypeSelect()
{

	int nIndx = this->m_cmbEegChnlType.GetCurSel();
	int nCount = this->m_cmbEegChnlType.GetCount();
	if ((nIndx != CB_ERR) && (nCount >= 1)) {
		this->m_nEegType = nIndx;

	}

}


BOOL CDlgSnsElectrodGeom::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->m_cmbEegChnlType.ResetContent();
	this->m_cmbEegChnlType.AddString(_T("Reference"));
	this->m_cmbEegChnlType.AddString(_T("Ground"));
	this->m_cmbEegChnlType.AddString(_T("EEG"));
	this->m_cmbEegChnlType.AddString(_T("Bipolar"));
	this->m_cmbEegChnlType.AddString(_T("EOG"));
	this->m_cmbEegChnlType.AddString(_T("EMG"));
	this->m_cmbEegChnlType.AddString(_T("ECG"));
	this->m_cmbEegChnlType.AddString(_T("iEEG"));
	this->m_cmbEegChnlType.AddString(_T("SEEG"));
	this->m_cmbEegChnlType.AddString(_T("Others"));

	this->m_cmbEegChnlType.SetCurSel(ELECTROD_TYPE_EEG_SNSR);

	this->_data2dlg();

	return TRUE;
}

void CDlgSnsElectrodGeom::OnBnClickedBtnApplyToData()
{
	_dlg2data();
}


void CDlgSnsElectrodGeom::OnBnClickedBtnUpdate()
{
	this->_data2dlg();
}
