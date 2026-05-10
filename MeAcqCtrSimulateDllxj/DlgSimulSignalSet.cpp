// DlgSimulSignalSet.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSimulSignalSet.h"
#include "afxdialogex.h"


// CDlgSimulSignalSet dialog

IMPLEMENT_DYNAMIC(CDlgSimulSignalSet, CDialogEx)

CDlgSimulSignalSet::CDlgSimulSignalSet(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSimulSignalSet::IDD, pParent)
	, m_pView(NULL)
	, m_pVirtMeSystem(NULL)
	, m_dFreqHz(1)
	, m_dAmpMeg(1)
	, m_dAmpEeg(1)
	, m_dAmpTrig(1)
	, m_dAmpOther(1)
	, m_bRandomizeAmplitudeSns(TRUE)
	, m_bRandomizeAmpSpatiotemporally(TRUE)
{

}

CDlgSimulSignalSet::~CDlgSimulSignalSet()
{
}

void CDlgSimulSignalSet::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CMB_SIMULATE_SIGNAL_TYPE, m_cmbSimulSignalType);
	DDX_Text(pDX, IDC_EDIT_FREQUENCY, m_dFreqHz);
	DDX_Text(pDX, IDC_EDIT_AMP_FACTOR_MEG, m_dAmpMeg);
	DDX_Text(pDX, IDC_EDIT_AMP_FACTOR_EEG, m_dAmpEeg);
	DDX_Text(pDX, IDC_EDIT_AMP_FACTOR_TRIG, m_dAmpTrig);
	DDX_Text(pDX, IDC_EDIT_AMP_FACTOR_TRIG2, m_dAmpOther);
	DDX_Check(pDX, IDC_CK_RANDOM_AMP_SENSOR, m_bRandomizeAmplitudeSns);
	DDX_Check(pDX, IDC_CK_RANDOM_AMP_SPATIOTEMPORAL, m_bRandomizeAmpSpatiotemporally);
}


BEGIN_MESSAGE_MAP(CDlgSimulSignalSet, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_UPDATE, &CDlgSimulSignalSet::OnBnClickedBtnUpdate)
	ON_BN_CLICKED(IDC_BTN_APPLY, &CDlgSimulSignalSet::OnBnClickedBtnApply)
	ON_BN_CLICKED(IDOK, &CDlgSimulSignalSet::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_CMB_SIMULATE_SIGNAL_TYPE, &CDlgSimulSignalSet::OnCbnSelchangeCmbSimulateSignalType)
	ON_BN_CLICKED(IDC_CK_RANDOM_AMP_SENSOR, &CDlgSimulSignalSet::OnBnClickedCkRandomAmpSensor)
	ON_BN_CLICKED(IDC_CK_RANDOM_AMP_SPATIOTEMPORAL, &CDlgSimulSignalSet::OnBnClickedCkRandomAmpSpatiotemporal)
END_MESSAGE_MAP()


// CDlgSimulSignalSet message handlers


BOOL CDlgSimulSignalSet::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_cmbSimulSignalType.ResetContent();
	m_cmbSimulSignalType.AddString(_T("Since"));
	m_cmbSimulSignalType.AddString(_T("Cosine"));
	m_cmbSimulSignalType.AddString(_T("Squre"));
	m_cmbSimulSignalType.AddString(_T("Gaussian"));
	m_cmbSimulSignalType.AddString(_T("Noise"));
	if (m_pVirtMeSystem) {
		m_cmbSimulSignalType.SetCurSel(m_pVirtMeSystem->m_nSimulationSignalType);
	} else {
		m_cmbSimulSignalType.SetCurSel(SIMUL_SIGNAL_SINE);
	}

	_data2dlg();

	return TRUE;   
}


int CDlgSimulSignalSet::_data2dlg()
{
	if (m_pVirtMeSystem) {
		m_dFreqHz = m_pVirtMeSystem->m_fWaveFreq;
		m_dAmpMeg = m_pVirtMeSystem->m_dAmpFactorMeg;
		m_dAmpEeg = m_pVirtMeSystem->m_dAmpFactorEeg;
		m_dAmpTrig = m_pVirtMeSystem->m_dAmpFactorTrig;
		m_dAmpOther = m_pVirtMeSystem->m_dAmpFactorBsc;
		m_bRandomizeAmplitudeSns = m_pVirtMeSystem->m_bRandAmpSns;
		m_bRandomizeAmpSpatiotemporally = m_pVirtMeSystem->m_bRdmAmpSpatioTemp;

		m_cmbSimulSignalType.SetCurSel(m_pVirtMeSystem->m_nSimulationSignalType);
	}
	UpdateData(false);

	return true;
}


int CDlgSimulSignalSet::_dlg2data()
{
	UpdateData();

	if (m_pVirtMeSystem) {
		m_pVirtMeSystem->m_fWaveFreq = m_dFreqHz;
		m_pVirtMeSystem->m_dAmpFactorMeg = m_dAmpMeg;
		m_pVirtMeSystem->m_dAmpFactorEeg = m_dAmpEeg;
		m_pVirtMeSystem->m_dAmpFactorTrig = m_dAmpTrig;
		m_pVirtMeSystem->m_dAmpFactorBsc = m_dAmpOther;
		m_pVirtMeSystem->m_bRandAmpSns = m_bRandomizeAmplitudeSns;
		m_pVirtMeSystem->m_bRdmAmpSpatioTemp = m_bRandomizeAmpSpatiotemporally;
		//int nIndex = m_cmbSimulSignalType.GetCurSel();
		//if (nIndex != CB_ERR) {
		//	m_pVirtMeSystem->m_nSimulationSignalType = nIndex;
		//}
	}
	UpdateData(false);
	return true;
}


void CDlgSimulSignalSet::OnBnClickedBtnUpdate()
{
	_data2dlg();

}


void CDlgSimulSignalSet::OnBnClickedBtnApply()
{
	_dlg2data();
	if (m_pVirtMeSystem) {
		if (!m_pVirtMeSystem->m_pMDTrial) {
			AfxMessageBox(_T("No data trial!"));
		} else {
			int nChnl = m_pVirtMeSystem->m_nRandomAmpSns;
			if (nChnl != m_pVirtMeSystem->m_pMDTrial->getTotalChannel()) {
				AfxMessageBox(_T("random buffer and Channel number error!?"));
				return;
			}
			if (nChnl > 0) {
				m_pVirtMeSystem->randomAmpSns(nChnl);
			}
		}

	}

	if (m_pView) {
		m_pView->Invalidate();
	}
}


void CDlgSimulSignalSet::OnBnClickedOk()
{
 	CDialogEx::OnOK();
}


void CDlgSimulSignalSet::OnCbnSelchangeCmbSimulateSignalType()
{
	this->UpdateData();

	int nIndex = m_cmbSimulSignalType.GetCurSel();
 	if (nIndex == CB_ERR) return;
	if (m_pVirtMeSystem) {
		m_pVirtMeSystem->m_nSimulationSignalType = nIndex;
	}
 
}


void CDlgSimulSignalSet::OnBnClickedCkRandomAmpSensor()
{
	this->UpdateData();
}


void CDlgSimulSignalSet::OnBnClickedCkRandomAmpSpatiotemporal()
{
	this->UpdateData();
}
