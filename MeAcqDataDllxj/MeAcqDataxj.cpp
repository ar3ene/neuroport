#include "stdafx.h"
#include "MeAcqDataxj.h"

#include "DlgAcqEegManager.h"
#include "DlgAcqElectrodeSetup.h"
#include "DlgAcqMagsensorSetup.h"
#include "DlgAcqMEGManager.h"


double CMeAcqDataxj::m_dMsiSelectX = 0;
double CMeAcqDataxj::m_dMsiSelectY = 0;
double CMeAcqDataxj::m_dMsiSelectZ = 0;

int CMeAcqDataxj::m_nSelectSeegProbeID = 0;
int CMeAcqDataxj::m_nSelectSeegProbeContactID = 0;
double CMeAcqDataxj::m_dSelectSeegProbeContactX = 0;
double CMeAcqDataxj::m_dSelectSeegProbeContactY = 0;
double CMeAcqDataxj::m_dSelectSeegProbeContactZ = 0;

CMeAcqDataxj::CMeAcqDataxj()
	: m_pDlgMegChnnlManager(NULL)
	, m_pDlgMegSensorSetup(NULL)
	, m_pDlgEegChnnlManager(NULL)
	, m_pDlgElectrodeSetup(NULL)
{
}


CMeAcqDataxj::~CMeAcqDataxj()
{
	if (this->m_pDlgMegChnnlManager) {
		delete this->m_pDlgMegChnnlManager;
		this->m_pDlgMegChnnlManager = NULL;
	}
	if (this->m_pDlgMegSensorSetup) {
		delete this->m_pDlgMegSensorSetup;
		this->m_pDlgMegSensorSetup = NULL;
	}

	if (this->m_pDlgEegChnnlManager) {
		delete this->m_pDlgEegChnnlManager;
		this->m_pDlgEegChnnlManager = NULL;
	}
	if (this->m_pDlgElectrodeSetup) {
		delete this->m_pDlgElectrodeSetup;
		this->m_pDlgElectrodeSetup = NULL;
	}

}

int CMeAcqDataxj::setMsiSelect3DPts2Me(double x, double y, double z)
{
	m_dMsiSelectX = x;
	m_dMsiSelectY = y;
	m_dMsiSelectZ = z;

	return true;
}

int CMeAcqDataxj::getMsiSelect3DPts2Me(double &x, double &y, double &z)
{

	x = m_dMsiSelectX;
	y = m_dMsiSelectY;
	z = m_dMsiSelectZ;

	return true;
}

int CMeAcqDataxj::getMsiSelect3DPtrs(double *&x, double *&y, double *&z)
{

	x = &m_dMsiSelectX;
	y = &m_dMsiSelectY;
	z = &m_dMsiSelectZ;

	return true;
}

int CMeAcqDataxj::setSeegProbContact2Me(double x, double y, double z)
{
	m_dSelectSeegProbeContactX = x;
	m_dSelectSeegProbeContactY = y;
	m_dSelectSeegProbeContactZ = z;

	return true;
}

int CMeAcqDataxj::getSeegProbContact2Me(double &x, double &y, double &z)
{

	x = m_dSelectSeegProbeContactX;
	y = m_dSelectSeegProbeContactY;
	z = m_dSelectSeegProbeContactZ;

	return true;
}


int CMeAcqDataxj::setTrialDataF(__int64 nTrials, __int64 nChannels, __int64 nSample, double* pData)
{
	return 0;
}


int CMeAcqDataxj::showMEGChannelManagers(CWnd *pView, int(*cbfSensorSetting)(int, int), int nTrial)
{
	if (this->m_nTotalTrial <= 0) {
		::AfxMessageBox(_T("There is no data!"));
		return false;
	}
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	//
	CDlgAcqMEGManager *pSs = NULL;
	if (!this->m_pDlgMegChnnlManager) {
		pSs = new CDlgAcqMEGManager();
		ASSERT(pSs);
		pSs->Create(IDD_MEG_SENSOR_MANAGER);
		this->m_pDlgMegChnnlManager = pSs;
	} else {
		pSs = (CDlgAcqMEGManager *)this->m_pDlgMegChnnlManager;
		ASSERT(pSs);
	}
	pSs->m_pMegData = this;
	if (pView) {
		pSs->m_pView = pView;
	}
	//if (cbfSensorSetting) {
	//	pSs->m_cbfSensorSetting = cbfSensorSetting;
	//}
	pSs->ShowWindow(SW_SHOW);
	pSs->data2dlg();
	pSs->SetForegroundWindow();

	return true;

}

int CMeAcqDataxj::showMEGSensorSetupDlg(CWnd* pView)
{
	//by default, it apply it all trial's current sensory;
	if (this->m_nTotalTrial <= 0) {
		::AfxMessageBox(_T("There is no data!"));
		return false;
	}
	CDlgAcqMagsensorSetup *pSsd = NULL;
	if (!this->m_pDlgMegSensorSetup) {
		pSsd = new CDlgAcqMagsensorSetup();
		ASSERT(pSsd);
		pSsd->Create(IDD_MEG_SENSOR_SETUP);
		ASSERT(pSsd);
		this->m_pDlgMegSensorSetup = pSsd;
	} else {
		pSsd = (CDlgAcqMagsensorSetup *)this->m_pDlgMegSensorSetup;
		ASSERT(pSsd);
	}
	pSsd->m_pMEGData9File = this;
	if (pView) {
		pSsd->m_pViewer = pView;
	}
	pSsd->ShowWindow(SW_SHOW);
	pSsd->_data2dlg();

	return true;
}

int CMeAcqDataxj::showEEGChannelManagers(CWnd *pView, int(*cbfSensorSetting)(int, int), int nTrial)
{
	if (this->m_nTotalTrial <= 0) {
		::AfxMessageBox(_T("There is no data!"));
		return false;
	}
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	//
	CDlgAcqEegManager *pSs = NULL;
	if (!this->m_pDlgEegChnnlManager) {
		pSs = new CDlgAcqEegManager();
		ASSERT(pSs);
		pSs->Create(IDD_EEG_CHANNEL_MANAGER);
		this->m_pDlgEegChnnlManager = pSs;
	} else {
		pSs = (CDlgAcqEegManager *)this->m_pDlgEegChnnlManager;
		ASSERT(pSs);
	}
	pSs->m_pMegData = this;
	if (pView) {
		pSs->m_pView = pView;
	}
	//if (cbfSensorSetting) {
	//	pSs->m_cbfSensorSetting = cbfSensorSetting;
	//}
	pSs->ShowWindow(SW_SHOW);
	pSs->data2dlg();

	return true;

}

int CMeAcqDataxj::showEEGSensorSetupDlg(CWnd* pView)
{
	//by default, it apply it all trial's current sensory;
	if (this->m_nTotalTrial <= 0) {
		::AfxMessageBox(_T("There is no data!"));
		return false;
	}
	CDlgAcqElectrodeSetup *pSsd = NULL;
	if (!this->m_pDlgElectrodeSetup) {
		pSsd = new CDlgAcqElectrodeSetup();
		ASSERT(pSsd);
		pSsd->Create(IDD_EEG_ELECTRODE_SETUP);
		ASSERT(pSsd);
		this->m_pDlgElectrodeSetup = pSsd;
	} else {
		pSsd = (CDlgAcqElectrodeSetup *)this->m_pDlgElectrodeSetup;
		ASSERT(pSsd);
	}
	pSsd->m_pMegData = this;
	if (pView) {
		pSsd->m_pViewer = pView;
	}
	pSsd->ShowWindow(SW_SHOW);
	pSsd->_data2dlg();

	return true;
}
