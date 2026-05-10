// DlgNiSetupxj.cpp : implementation file
//

#include "stdafx.h"
#include "DlgNiSetupxj.h"
#include "afxdialogex.h"


// CDlgNiSetupxj dialog

IMPLEMENT_DYNAMIC(CDlgNiSetupxj, CDialogEx)

CDlgNiSetupxj::CDlgNiSetupxj(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgNiSetupxj::IDD, pParent)
	, m_pMeNicDaq9171Driver(NULL)
	, m_nSamplePerChnlTime(1)
	, m_sConfigMeSystemType(_T(""))
	, m_dMeasureValueMin(0)
	, m_dMeasureValueMax(0)
{

}

CDlgNiSetupxj::~CDlgNiSetupxj()
{

}

void CDlgNiSetupxj::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_SAMPLE_CHNL, m_nSamplePerChnlTime);
	DDX_Control(pDX, IDC_COMB_LINKMODE_SAMPRATE, m_cmbLinkModeSampRate);
	DDX_Control(pDX, IDC_COMB_NI_DEVICE_LIST, m_cmbNiDvcList);
	DDX_Control(pDX, IDC_COMB_NI_DEVICE_LIST2, m_cmbPin2ChnlList);
	DDX_Text(pDX, IDC_EDIT_CONFIG_ME_SYSTEM_TYPE, m_sConfigMeSystemType);
	DDX_Text(pDX, IDC_EDIT_MINIMUM_VALUE_MEASURE, m_dMeasureValueMin);
	DDX_Text(pDX, IDC_EDIT_MAXIMUM_VALUE_MEASURE, m_dMeasureValueMax);
}


BEGIN_MESSAGE_MAP(CDlgNiSetupxj, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMB_LINKMODE_SAMPRATE, &CDlgNiSetupxj::OnCbnSelchangeCombLinkmodeSamprate)
	ON_BN_CLICKED(IDOK, &CDlgNiSetupxj::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT_SAMPLE_CHNL, &CDlgNiSetupxj::OnEnChangeEditSampleChnl)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE, &CDlgNiSetupxj::OnBnClickedButtonUpdate)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &CDlgNiSetupxj::OnBnClickedButtonApply)
	ON_BN_CLICKED(IDC_BUTTON_CREAT_TASK, &CDlgNiSetupxj::OnBnClickedButtonCreatTask)
	ON_BN_CLICKED(IDC_BUTTON_CLEAN_TASK, &CDlgNiSetupxj::OnBnClickedButtonCleanTask)
END_MESSAGE_MAP()


// CDlgNiSetupxj message handlers


BOOL CDlgNiSetupxj::OnInitDialog()
{
	CDialogEx::OnInitDialog();
 
	if (m_pMeNicDaq9171Driver) {
		data2dlg();// m_pMeNicDaq9171Driver->setupSampRate(m_cmbLinkModeSampRate);
	}
	return TRUE;  

}


int CDlgNiSetupxj::data2dlg()
{
	if (m_pMeNicDaq9171Driver) {
		m_pMeNicDaq9171Driver->setupSampRate(m_cmbLinkModeSampRate);
		m_pMeNicDaq9171Driver->updateDeviceLIst(m_cmbNiDvcList);
		m_pMeNicDaq9171Driver->updatePin2ChnlList(m_cmbPin2ChnlList);

		m_sConfigMeSystemType = DEVICE_LINK_NAME[m_pMeNicDaq9171Driver->m_nDeviceType];

		m_nSamplePerChnlTime = m_pMeNicDaq9171Driver->m_nSamplePerChnl;
		m_dMeasureValueMax = m_pMeNicDaq9171Driver->m_dAmpExpectMax;
		m_dMeasureValueMin = m_pMeNicDaq9171Driver->m_dAmpExpectMin;


	}
	UpdateData(false);

	return true;
}


int CDlgNiSetupxj::dlg2data()
{
	UpdateData();
	if (m_pMeNicDaq9171Driver) {
		if ((NI9205DAQACQ_STAGE_MONITORING == m_pMeNicDaq9171Driver->m_nAcqStage) ||
			(NI9205DAQACQ_STAGE_RECORDING == m_pMeNicDaq9171Driver->m_nAcqStage)) {
			AfxMessageBox(_T("Monitoring/Recording in progress..., No change!"));
			return false;
		}
		m_pMeNicDaq9171Driver->m_nSamplePerChnl = m_nSamplePerChnlTime;
		m_pMeNicDaq9171Driver->m_dAmpExpectMax = m_dMeasureValueMax;
		m_pMeNicDaq9171Driver->m_dAmpExpectMin = m_dMeasureValueMin;

	}
	return true;
}

void CDlgNiSetupxj::OnCbnSelchangeCombLinkmodeSamprate()
{
	if (m_pMeNicDaq9171Driver) {
		m_pMeNicDaq9171Driver->getSampRate(m_cmbLinkModeSampRate);

	}
}


void CDlgNiSetupxj::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CDlgNiSetupxj::OnEnChangeEditSampleChnl()
{
	UpdateData();
	
}


void CDlgNiSetupxj::OnBnClickedButtonUpdate()
{
	data2dlg();
}


void CDlgNiSetupxj::OnBnClickedButtonApply()
{
	dlg2data();
}


void CDlgNiSetupxj::OnBnClickedButtonCreatTask()
{
	UpdateData();
	if (m_pMeNicDaq9171Driver) {
		if ((NI9205DAQACQ_STAGE_MONITORING == m_pMeNicDaq9171Driver->m_nAcqStage) ||
			(NI9205DAQACQ_STAGE_RECORDING == m_pMeNicDaq9171Driver->m_nAcqStage)) {
			AfxMessageBox(_T("Monitoring/Recording in progress..., No change!"));
			return;
		}

		m_pMeNicDaq9171Driver->creatTask4PinChnlTimeClock(-1);
	}
}


void CDlgNiSetupxj::OnBnClickedButtonCleanTask()
{
	UpdateData();
	if (m_pMeNicDaq9171Driver) {
		if ((NI9205DAQACQ_STAGE_MONITORING == m_pMeNicDaq9171Driver->m_nAcqStage) ||
			(NI9205DAQACQ_STAGE_RECORDING == m_pMeNicDaq9171Driver->m_nAcqStage)) {
			AfxMessageBox(_T("Monitoring/Recording in progress..., No change!"));
			return;
		}

		m_pMeNicDaq9171Driver->stopCheckCleanTask();
	}
}
