#include "stdafx.h"
#include "DigitDataxj.h"
#include "DlgDigitDataManager.h"

CDigitDataxj::CDigitDataxj()
{	
	m_pDlgManagerFiducal = NULL;
	m_pDlgManagerSensor = NULL;
	m_pDlgManagerShape = NULL;
	m_pDlgManagerTrack = NULL;

}

CDigitDataxj::~CDigitDataxj()
{
	if (this->m_pDlgManagerFiducal) {
		delete this->m_pDlgManagerFiducal;
		this->m_pDlgManagerFiducal = NULL;
	}
	if (this->m_pDlgManagerSensor) {
		delete this->m_pDlgManagerSensor;
		this->m_pDlgManagerSensor = NULL;
	}
	if (this->m_pDlgManagerShape) {
		delete this->m_pDlgManagerShape;
		this->m_pDlgManagerShape = NULL;
	}
	if (this->m_pDlgManagerTrack) {
		delete this->m_pDlgManagerTrack;
		this->m_pDlgManagerTrack = NULL;
	}

}

int CDigitDataxj::showDlgDataManagerFdc()
{
	CDlgDigitDataManager *pDlgdm=NULL;
	if (!this->m_pDlgManagerSensor) {
		pDlgdm = new CDlgDigitDataManager();
		pDlgdm->m_sWindowText = _T("Fiducial Manager");
		pDlgdm->m_listDigitDataxj.m_sListPtName = _T("Fiducial");
		pDlgdm->Create(IDD_DIGITDATA_POINTS_MANAGER);
		pDlgdm->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	} else {
		pDlgdm = (CDlgDigitDataManager *)m_pDlgManagerSensor;
	}
	pDlgdm->m_listDigitDataxj.m_pDlgDigitDataManager = pDlgdm;
	pDlgdm->m_listDigitDataxj.m_pnTotalPts = &m_nFiducialPt;
	pDlgdm->m_listDigitDataxj.m_pDigitPtxj = &m_fiducialPts[0];
	pDlgdm->m_listDigitDataxj.upDateAllDigitPts();
	pDlgdm->ShowWindow(SW_SHOW);

	return true;
}

int CDigitDataxj::showDlgDataManagerSns()
{
	CDlgDigitDataManager *pDlgdm=NULL;
	if (!this->m_pDlgManagerSensor) {
		pDlgdm = new CDlgDigitDataManager();
		pDlgdm->m_sWindowText = _T("Digital Sensor Manager");
		pDlgdm->m_listDigitDataxj.m_sListPtName = _T("Sensor");
		pDlgdm->Create(IDD_DIGITDATA_POINTS_MANAGER);
		pDlgdm->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	} else {
		pDlgdm = (CDlgDigitDataManager *)m_pDlgManagerSensor;
	}
	pDlgdm->m_listDigitDataxj.m_pDlgDigitDataManager = pDlgdm;
	pDlgdm->m_listDigitDataxj.m_pnTotalPts = &m_nSensorPt;
	pDlgdm->m_listDigitDataxj.m_pDigitPtxj = &m_sensorPts[0];
	pDlgdm->m_listDigitDataxj.upDateAllDigitPts();
	pDlgdm->ShowWindow(SW_SHOW);

	return true;
}

int CDigitDataxj::showDlgDataManagerShp()
{
	CDlgDigitDataManager *pDlgdm=NULL;
	if (!this->m_pDlgManagerShape) {
		pDlgdm = new CDlgDigitDataManager();
		pDlgdm->m_sWindowText = _T("Shape Manager");
		pDlgdm->m_listDigitDataxj.m_sListPtName = _T("Shape");
		pDlgdm->Create(IDD_DIGITDATA_POINTS_MANAGER);
		pDlgdm->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	} else {
		pDlgdm = (CDlgDigitDataManager *)m_pDlgManagerShape;
	}
	pDlgdm->m_listDigitDataxj.m_pDlgDigitDataManager = pDlgdm;
	pDlgdm->m_listDigitDataxj.m_pnTotalPts = &m_nShapePt;
	pDlgdm->m_listDigitDataxj.m_pDigitPtxj = &m_shapePts[0];
	pDlgdm->m_listDigitDataxj.upDateAllDigitPts();
	pDlgdm->ShowWindow(SW_SHOW);

	return true;
}

int CDigitDataxj::showDlgDataManagerTrk()
{
	CDlgDigitDataManager *pDlgdm=NULL;
	if (!this->m_pDlgManagerTrack) {
		pDlgdm = new CDlgDigitDataManager();
		pDlgdm->m_sWindowText = _T("Track Manager");
		pDlgdm->m_listDigitDataxj.m_sListPtName = _T("Track");
		pDlgdm->Create(IDD_DIGITDATA_POINTS_MANAGER);
		pDlgdm->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	} else {
		pDlgdm = (CDlgDigitDataManager *)m_pDlgManagerTrack;
	}
	pDlgdm->m_listDigitDataxj.m_pDlgDigitDataManager = pDlgdm;
	pDlgdm->m_listDigitDataxj.m_pnTotalPts = &m_nTrackPoints;
	pDlgdm->m_listDigitDataxj.m_pDigitPtxj = &m_trackPts[0];
	pDlgdm->m_listDigitDataxj.upDateAllDigitPts();
	pDlgdm->ShowWindow(SW_SHOW);

	return true;
}
