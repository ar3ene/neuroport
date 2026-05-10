// StaticMeAcqView.cpp : implementation file
//

#include "pch.h"  
#include "MeAcq.h"
#include "StaticMeAcqView.h"
CStatic* g_pViewer01 = NULL;

int  g_cbfUpdateViewers(bool bErase)
{
	if (g_pViewer01){
		g_pViewer01->Invalidate(bErase);
		return true;
	}

	return false;
}

int digitTrackCallbackFunction(float x, float y, float z)
{
	//if (g_p3DSurfaceMaker01) {
	//	if (g_pbCutMRI4IGTProbe) {
	//		if (*g_pbCutMRI4IGTProbe) {
	//			//g_p3DSurfaceMaker01->cutDipoleShow(x, y, z, NULL, NULL, false);
	//		}
	//	}
	//	g_p3DSurfaceMaker01->set2DPlanes4DigitTrack(x, y, z);
//	}
	if (g_pViewer01) {
		g_pViewer01->Invalidate(false);
	}
	//TRACE("%0.1f %0.1f %0.1f \n", x,y,z);
	return true;
}


IMPLEMENT_DYNAMIC(CStaticMeAcqView, CStatic)

CStaticMeAcqView::CStaticMeAcqView()
: m_uWorkMode(MSA_MODE_NORMAL)
, m_pDlgSetupAcq(NULL)
, m_pDlgParent(NULL)
, m_pFaceserialPort(NULL)
, m_pHdwrConfigUser(NULL)
, m_nAcqStage(ACT_STATE_NONE)

, m_pDigitTrackFacexj(NULL)
, m_bDigitizeSnsPosition(0)
{

	m_pMegData = NULL;
	m_pTrialAcq = NULL;
	//m_pTrialRecord = NULL;

	m_pFaceMeAcqxj = NULL; 

	m_pWifiUti = NULL;

	this->m_pBitmapMemo = NULL;
	this->m_pDcMemo = NULL;
	this->m_pAcqDraw = NULL;

	m_cbfDigitTrackCallbackFunction = digitTrackCallbackFunction;
	m_cbfInvalidViewers = g_cbfUpdateViewers;
	g_pViewer01 = this;
}

CStaticMeAcqView::~CStaticMeAcqView()
{
	m_pDlgParent = NULL;
 
	cleanAcqface();

	cleanHardware();

	cleanDataParam();

	_cleanMemoDraw();

	cleanAcqDraw();

	cleanWifiUti();

	if (m_pDlgSetupAcq) {
		delete m_pDlgSetupAcq;
		m_pDlgSetupAcq = NULL;
	}

}


BEGIN_MESSAGE_MAP(CStaticMeAcqView, CStatic)
END_MESSAGE_MAP()



// CStaticMeAcqView message handlers

int CStaticMeAcqView::checkInitConfigHdwrUser()
{
	if (!m_pHdwrConfigUser) {
		m_pHdwrConfigUser = new CHdwrConfigxj();
		if (!m_pHdwrConfigUser) {
			AfxMessageBox(_T("Find hardware initialization information error!?"));
			return false;
		}
		 m_pHdwrConfigUser->m_sSectionHdwrModel = MEACQMANAGE_HDWR_SECTION;
 	}

	return true;
}



int CStaticMeAcqView::manageAcqInitInfo(int nKeep)
{
	//keep the root configuration;
	if (nKeep) {
		if (m_pHdwrConfigUser) {
			m_pHdwrConfigUser->m_sSectionHdwrModel = MEACQMANAGE_HDWR_SECTION;
			m_pHdwrConfigUser->manageInitInfo(nKeep);
		}
	} else {//open
		if (checkInitConfigHdwrUser()) {
			assert(false == nKeep);
			m_pHdwrConfigUser->m_sSectionHdwrModel = MEACQMANAGE_HDWR_SECTION;
			if (!m_pHdwrConfigUser->manageInitInfo(nKeep)) {
				AfxMessageBox(_T("Rectrieve hardware configuration failed!?"));
			}
		}
	}

	//keep the driver and device configuraton;
	if (nKeep) {
		if (m_pFaceMeAcqxj) {
			m_pFaceMeAcqxj->manageAcqInitInfo(nKeep);
		}
	} else {
		if (checkInitAcqface()) {
			m_pFaceMeAcqxj->manageAcqInitInfo(nKeep);
		}
	}

	return true;
}



int CStaticMeAcqView::checkInitDraw()
{
	if (!m_pAcqDraw) {
		m_pAcqDraw = new CAcqDrawxj;
		if (!m_pAcqDraw) {
			AfxMessageBox(_T("Initialize AcqDraw error!?"));
			return false;
		}
	}
	m_pAcqDraw->acqReady4draw();

	return true;
}


int CStaticMeAcqView::cleanAcqDraw()
{
	if (m_pAcqDraw) {
		delete m_pAcqDraw;
		m_pAcqDraw = NULL;
	}
	return true;
}


int CStaticMeAcqView::_cleanMemoDraw()
{
	if (this->m_pBitmapMemo) {
		delete this->m_pBitmapMemo;
		this->m_pBitmapMemo = NULL;
	}
	if (this->m_pDcMemo) {
		delete this->m_pDcMemo;
		this->m_pDcMemo = NULL;
	}
	return true;
}

 
int CStaticMeAcqView::checkInitDataTmp4Acq(BOOL bRecord)
{
	if (!setupAcq()) return false;
	assert(m_pDlgSetupAcq->m_nTrial >= 1);
	assert(m_pDlgSetupAcq->m_nTrialPoints >= 1);
	if (m_pDlgSetupAcq->m_nTrialPoints < ACQ_SAMPL_MIN) m_pDlgSetupAcq->m_nTrialPoints = ACQ_SAMPL_MIN;
	ASSERT(m_pMegData);
 
	CMEGRecordInfoxj* pRcd = m_pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
	pRcd->m_nTrials = m_pDlgSetupAcq->m_nTrial;
	pRcd->m_nSamples = m_pDlgSetupAcq->m_nTrialPoints;

	//must have monitor
	if (!m_pFaceMeAcqxj->_09CheckInitTrlChn(m_pMegData, false)) {
		AfxMessageBox(_T("Check and initialize Channels: failed!?"));
		return false;
	}
	ASSERT(m_pMegData->m_pTrialAcq);
	m_pTrialAcq = m_pMegData->m_pTrialAcq;// getTrialxj(0);
	if (!m_pTrialAcq) {
		AfxMessageBox(_T("Allocate MEG/EEG trials: failed?!"));
		return false;
	}

	if (bRecord) {
		if (!m_pFaceMeAcqxj->_09CheckInitTrlChn(m_pMegData, true)) {
			AfxMessageBox(_T("Check and initialize Channels: failed!?"));
			return false;
		}
		CMEGRecordInfoxj* pRcd = m_pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
		int nTrial = pRcd->m_nTrials;			ASSERT(nTrial >= 1);
		__int64 nSample = pRcd->m_nSamples;		  ASSERT(nSample >= 1);
		int bInit = true;
		if (nTrial != m_pMegData->getTotalTrial()) bInit = false;
		if (nSample != m_pMegData->getTotalSample()) bInit = false;
	}


	//check init show/hide channels;
	m_pMegData->checkInitChnlParam(m_pTrialAcq);

	//setup show;
	int nChnl = m_pMegData->getTotalChannel();
	if (checkInitDraw()) {
		 m_pAcqDraw->m_bFirstDrawAll = true;
 		m_pAcqDraw->checkInitColumn4Chnl(nChnl);
	}

	//final check hardware;
	if (!m_pFaceMeAcqxj->setupDevices(m_pHdwrConfigUser, m_pFaceserialPort, m_pMegData)) {
		return false;
	}
 

	return true;

}

int CStaticMeAcqView::checkInitAcgSns()
{
	assert(m_pFaceMeAcqxj);
 	
	return m_pFaceMeAcqxj->_03makeAcqSns();
 
}

int CStaticMeAcqView::updateAcqData()
{
	if (this->m_pMegData) {
		this->m_pTrialAcq = this->m_pMegData->m_pTrialAcq;// getTrialxj();
		if (this->m_pTrialAcq) return true;
	}
	return false;
}


int CStaticMeAcqView::checkInitAcqface()
{
	if (!m_pFaceMeAcqxj) {
		m_pFaceMeAcqxj = new CFaceMeAcqxj();
		if (!m_pFaceMeAcqxj) return false;
	}
	return true;
}


int CStaticMeAcqView::cleanAcqface()
{
	if (m_pFaceMeAcqxj) {
		delete m_pFaceMeAcqxj;
		m_pFaceMeAcqxj = NULL;
	}
	return true;
}


int CStaticMeAcqView::findConnectHdwr()
{ 
	if (!checkInitConfigHdwrUser()) return false;
	if (!checkSelectHdwrSupport()) return false;
	if (!checkInitAcqface()) return false;
	//connection;
	switch (m_pHdwrConfigUser->m_nDriverType) {
		case  ACQ_DRIVER_OPENBCIWIFI:

			break;
		default:
		if (!checkInitFaceSerialPort()) return false;
			break;
	}
 
	if (!checkinitMegDataParam()) return false;

	if (m_pFaceMeAcqxj) {
		return m_pFaceMeAcqxj->_01findConnectHdwr(m_pHdwrConfigUser, m_pFaceserialPort, m_pMegData);
	}

	return false;

}


int CStaticMeAcqView::checkinitMegDataParam()
{
	if (!m_pMegData) {
		m_pMegData = new CMeAcqDataxj();
		if (!m_pMegData) {
			AfxMessageBox(_T("Initialize data parameter error!?"));
			return false;
		}	
	}
	return true;
}


int CStaticMeAcqView::cleanHardware()
{
	if (m_pFaceMeAcqxj) {
		return m_pFaceMeAcqxj->cleanHdwr();
	}
	return false;
	//if (m_pHdwInfo) {
	//	delete m_pHdwInfo;
	//	m_pHdwInfo = NULL;
	//}
	//return true;
}


int CStaticMeAcqView::cleanDataParam()
{
	if (m_pMegData) {
 		m_pMegData->saveAllTrials();
		m_pMegData->saveDataset4Record();
		delete m_pMegData;
		m_pMegData = NULL;
	}
	return true;
}

int CStaticMeAcqView::checkInitFaceSerialPort()
{
	if (!m_pFaceserialPort) {
		m_pFaceserialPort = new CFaceMegSerialPortxj();
		if (!m_pFaceserialPort) {
			AfxMessageBox(_T("Initialize serial port error!?"));
			return false;
		}
	}

	return true;
}

int CStaticMeAcqView::connectCom2device(CMegSerialPortxj* pCom)
{
	if (pCom) {
		if (m_pFaceMeAcqxj) {
			return m_pFaceMeAcqxj->_02connectCom2Device(m_pHdwrConfigUser, pCom, m_pMegData);
 		}
	}  

	return false;
}


int CStaticMeAcqView::setupAcq()
{
	//assuming port, hardware and sensors have been initialized; 
	if (!m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please select Menu->Devices to find and verify hardware first!?"));
		return false;
	}
	assert(m_pFaceMeAcqxj);
	CAcqDriverxj* pDriver = m_pFaceMeAcqxj->getDeviceDriver();
	if (!pDriver) {
		AfxMessageBox(_T("Please select Menu->Devices to find and verify hardware first!?"));
		return false;
	}
	CHardWareInfoxj* pDevice = m_pFaceMeAcqxj->getHdwrDevice();
	if(!pDevice){
		AfxMessageBox(_T("Please select Menu->Devices to find and verify hardware first!?"));
		return false;
	}

	//
	if (!checkinitMegDataParam()) return false;
	ASSERT(m_pMegData);

	if (!m_pDlgSetupAcq) {
		m_pDlgSetupAcq = new CDlgSetupAcq();
		if (!m_pDlgSetupAcq) return false;
	}  

	m_pDlgSetupAcq->m_pFaceMeAcqxj = m_pFaceMeAcqxj;
	m_pDlgSetupAcq->m_pMegData = m_pMegData;
	m_pDlgSetupAcq->m_pStaticMeAcqView = this;
	m_pDlgSetupAcq->updateDataFold4date();//for save data;

	if (IDOK == m_pDlgSetupAcq->DoModal()) {
		TRACE("driver:%d \n", m_pFaceMeAcqxj->m_nAcqDriverType);
		m_pMegData->m_sDirectory = m_pDlgSetupAcq->m_sFileDirDate;
		m_pMegData->m_sFileName = m_pDlgSetupAcq->m_sFileName;
		m_pMegData->m_nRecordMode = m_pDlgSetupAcq->m_nRecordMode;

		return true;
	} else {
		return false;
	}
 
}


int CStaticMeAcqView::checkSelectHdwrSupport()
{
	if (!m_pHdwrConfigUser) return false;

	//here takes care drivers, the driver will take care of deviceds;
	if (!m_pHdwrConfigUser->isDriverValide()) {
		if (IDYES == AfxMessageBox(_T("No valide device system !! Use virtual device!?"), MB_YESNO)) {
			return m_pHdwrConfigUser->virtualDevice();
		} else {
			AfxMessageBox(_T("Please select and check hardware system once!?"));
			return false;
		}
	}

	return true;
}


int CStaticMeAcqView::checkInit4Record()
{
	//assuming the recordings have already been setup
	if (!m_pMegData->checkCreateDir(m_pDlgSetupAcq->m_sFileDirDate)) {
		AfxMessageBox(_T("Acq Data storage error!?"));
		setupAcq();
		return false;
	}
 




	return true;
	//m_pMegData->m_sFileName = m_pDlgSetupAcq->m_sFileName;
	//m_pMegData->m_nRecordMode = m_pDlgSetupAcq->m_nRecordMode;

}


int CStaticMeAcqView::cleanWifiUti()
{
	if (m_pWifiUti) {
		delete m_pWifiUti;
		m_pWifiUti = NULL;
	}

	return true;
}


int CStaticMeAcqView::cleanDigitTrack()
{
	if (m_pDigitTrackFacexj) {
		delete m_pDigitTrackFacexj;
		m_pDigitTrackFacexj = NULL;
	}

	return true;
}
