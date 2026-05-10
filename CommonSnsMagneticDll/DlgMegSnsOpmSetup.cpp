// DlgMegSnsOpmSetup.cpp : implementation file
//

#include "stdafx.h"
#include "DlgMegSnsOpmSetup.h"
#include "afxdialogex.h"


// CDlgMegSnsOpmSetup dialog

IMPLEMENT_DYNAMIC(CDlgMegSnsOpmSetup, CDialogEx)

CDlgMegSnsOpmSetup::CDlgMegSnsOpmSetup(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgMegSnsOpmSetup::IDD, pParent)
	, m_sNameVapor(_T("Vapor"))
	, m_sNameGradOpm(_T("OPM"))
	, m_dPositionX(0)
	, m_dPositionY(0)
	, m_dPositionZ(0)
	, m_dDirectionX(0)
	, m_dDirectionY(0)
	, m_dDirectionZ(0)
	, m_dProperGain(0)
	, m_pMEGSensor(NULL)
{

}

CDlgMegSnsOpmSetup::~CDlgMegSnsOpmSetup()
{
}

void CDlgMegSnsOpmSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_VAPORS, m_cmbVapors);
	DDX_Control(pDX, IDC_COMBO_SNS_TYPE, m_cmbMegSnsType);
	DDX_Text(pDX, IDC_EDIT_NAME_VAPOR, m_sNameVapor);
	DDX_Text(pDX, IDC_EDIT_NAME_GRADOPM, m_sNameGradOpm);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNX, m_dPositionX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNY, m_dPositionY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNZ, m_dPositionZ);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRX, m_dDirectionX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRY, m_dDirectionY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRZ, m_dDirectionZ);
	DDX_Text(pDX, IDC_EDIT_PROPER_GAIN, m_dProperGain);
}


BEGIN_MESSAGE_MAP(CDlgMegSnsOpmSetup, CDialogEx)
	ON_BN_CLICKED(IDC_ADD_VAPOR, &CDlgMegSnsOpmSetup::OnBnClickedAddVapor)
	ON_CBN_SELCHANGE(IDC_COMBO_VAPORS, &CDlgMegSnsOpmSetup::OnCbnSelchangeComboVapors)
	ON_CBN_SELCHANGE(IDC_COMBO_SNS_TYPE, &CDlgMegSnsOpmSetup::OnCbnSelchangeComboSnsType)
	ON_BN_CLICKED(IDOK, &CDlgMegSnsOpmSetup::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgMegSnsOpmSetup message handlers


int CDlgMegSnsOpmSetup::_data2dlg()
{
	if (!m_pMEGSensor) return false;
	if (MESNS_HDW_MODE_OPM != m_pMEGSensor->m_nHdwMode)	return false;

	//must be OPM sensor;
	if (m_pMEGSensor->m_nSnsrType < MSNS_OPM_TYPE_SNS) {
		m_pMEGSensor->m_nSnsrType = MSNS_OPM_TYPE_SNS;
 	}
	m_cmbMegSnsType.ResetContent();
	m_cmbMegSnsType.AddString(_T("OPM Sensor"));
	m_cmbMegSnsType.AddString(_T("OPM Reference"));
	switch (m_pMEGSensor->m_nSnsrType) {
		case  MSNS_OPM_TYPE_SNS:
			m_cmbMegSnsType.SetCurSel(0);
			break;
		case MSNS_OPM_TYPE_REF:
			m_cmbMegSnsType.SetCurSel(1);
			break;
		default:
			m_cmbMegSnsType.SetCurSel(0);
	}

	//OPM gradient;
	CMegOpmxj* pMegOpm = m_pMEGSensor->m_hdwMode.pOpm; 
	if (!pMegOpm) return false;

	m_sNameGradOpm = pMegOpm->m_sNameGradSns;

	int nVcrn = pMegOpm->m_nCurrentOpm;
	m_sNameVapor = pMegOpm->m_megOpmDewa[nVcrn].m_sTypeName;

	m_pMEGSensor->getSnsPos(-1, nVcrn, m_dPositionX, m_dPositionY, m_dPositionZ);
	m_pMEGSensor->getSnsOrn(-1, nVcrn, m_dDirectionX, m_dDirectionY, m_dDirectionZ);

	m_cmbVapors.ResetContent();
	for (int i = 0; i < pMegOpm->m_nTotalOpms; i++) {
		m_cmbVapors.AddString(pMegOpm->m_megOpmDewa[i].m_sTypeName);
	}
	m_cmbVapors.SetCurSel(nVcrn);

	this->UpdateData(false);

	return true;
 }


int CDlgMegSnsOpmSetup::_dlg2data()
{
	this->UpdateData();

	if (!m_pMEGSensor) return false;
	if (MESNS_HDW_MODE_OPM != m_pMEGSensor->m_nHdwMode)	return false;
	CMegOpmxj* pMegOpm = m_pMEGSensor->m_hdwMode.pOpm; 
	if (!pMegOpm) return false;

	m_sNameGradOpm = pMegOpm->m_sNameGradSns;

	int nVcrn = pMegOpm->m_nCurrentOpm;
	 pMegOpm->m_megOpmDewa[nVcrn].m_sTypeName= m_sNameVapor;

	m_pMEGSensor->setSnsPos(-1, nVcrn, m_dPositionX, m_dPositionY, m_dPositionZ);
	m_pMEGSensor->setSnsOrn(-1, nVcrn, m_dDirectionX, m_dDirectionY, m_dDirectionZ);

	//this->UpdateData(false);

	return true;
}


void CDlgMegSnsOpmSetup::OnBnClickedAddVapor()
{
	// TODO: Add your control notification handler code here
}


BOOL CDlgMegSnsOpmSetup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	_data2dlg();

	return TRUE;  

}


void CDlgMegSnsOpmSetup::OnCbnSelchangeComboVapors()
{
	int nVapor = m_cmbVapors.GetCurSel();
	int nCount = m_cmbVapors.GetCount();
	if ((nVapor != CB_ERR) && (nCount > 1)) {
		if (m_pMEGSensor) {
			CMegOpmxj* pMegOpm = m_pMEGSensor->m_hdwMode.pOpm;
			if (pMegOpm) {
				pMegOpm->m_nTotalOpms = nCount;
				pMegOpm->m_nCurrentOpm = nVapor;

				int nVcrn = pMegOpm->m_nCurrentOpm;
				m_sNameVapor = pMegOpm->m_megOpmDewa[nVcrn].m_sTypeName;

				m_pMEGSensor->getSnsPos(-1, nVcrn, m_dPositionX, m_dPositionY, m_dPositionZ);
				m_pMEGSensor->getSnsOrn(-1, nVcrn, m_dDirectionX, m_dDirectionY, m_dDirectionZ);

				UpdateData(false);
			}
 		}
 	}

}


void CDlgMegSnsOpmSetup::OnCbnSelchangeComboSnsType()
{
	int nVapor = m_cmbMegSnsType.GetCurSel();
	int nCount = m_cmbMegSnsType.GetCount();
	if ((nVapor != CB_ERR) && (nCount > 1)) {
		switch (nVapor) {
			case 0:
				//m_pMEGSensor->m_nSnsHdwType = MSNS_OPM_TYPE_SNS;
				m_pMEGSensor->m_nSnsrType = MSNS_OPM_TYPE_SNS;
				break;
			case 1:
				//m_pMEGSensor->m_nSnsHdwType = MSNS_OPM_TYPE_REF;
				m_pMEGSensor->m_nSnsrType = MSNS_OPM_TYPE_REF;
				break;
			default:
 				//m_pMEGSensor->m_nSnsHdwType = MSNS_OPM_TYPE_SNS;
				m_pMEGSensor->m_nSnsrType = MSNS_OPM_TYPE_SNS;
		}
 	}
}


void CDlgMegSnsOpmSetup::OnBnClickedOk()
{
	_dlg2data();

	CDialogEx::OnOK();
}
