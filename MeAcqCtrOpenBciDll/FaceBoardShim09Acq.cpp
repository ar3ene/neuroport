#include "stdafx.h"
#include "FaceBoardShim09Acq.h"


UINT acqWifiOpenBciMonit(LPVOID pParam)
{
	//
	CFaceBoardShim09Acq *pBciOpen = (CFaceBoardShim09Acq *)pParam;
	ASSERT(pBciOpen);

	pBciOpen->amPostMessage(WMU_MEACQ_START, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_MONITORING;

	switch (pBciOpen->m_nReadStreamMode) {
		case OBW_READSTREAM0FAST:
			pBciOpen->s0ReadStream();
			break;
		default:
			assert(false);
			break;
	}

	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_MONITORDONE;
	pBciOpen->m_pWnThOpenBciMonit = NULL;
	pBciOpen->amPostMessage(WMU_MEACQ_STOP, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	AfxEndThread(0);

	return 0;
}

UINT acqWifiOpenBciRecord(LPVOID pParam)
{
	//
	CFaceBoardShim09Acq *pBciOpen = (CFaceBoardShim09Acq *)pParam;
	ASSERT(pBciOpen);

	pBciOpen->amPostMessage(WMU_MEACQ_START, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_RECORDING;

	switch (pBciOpen->m_nReadStreamMode) {
		case OBW_READSTREAM0FAST:
			pBciOpen->s0ReadStream();
			break;
		default:
			assert(false);
			break;
	}

	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_pWnThOpenBciRecord = NULL;
	pBciOpen->amPostMessage(WMU_MEACQ_STOP, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	AfxEndThread(0);

	return 0;
}


CFaceBoardShim09Acq::CFaceBoardShim09Acq()
{
}


CFaceBoardShim09Acq::~CFaceBoardShim09Acq()
{
}


CNeuromoreArray<CAcqChnlGeomxj*>* CFaceBoardShim09Acq::getHdwrAcg()
{
	CMeBoardxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return NULL;

	return &pDvcBd->m_chnlGeomAry;
}


int CFaceBoardShim09Acq::setupAcg(CWnd* pView, CDialog* pDlgParent)
{
	CMeBoardxj* pDvcBd = getDevice(false);

	if (pDvcBd) {
		return 	pDvcBd->setup(pView, pDlgParent);
	}
	return false;
}


int CFaceBoardShim09Acq::_01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData, CExgDriverBciOpenxj* pExgDriver)
{
	if (pMegData) {
		m_pMegData = pMegData;
	} else {
		pMegData = m_pMegData;
	}

	if (pHdwrCnfg) {
		m_aDeviceConfigUserSet = pHdwrCnfg;
	} else {
		pHdwrCnfg = m_aDeviceConfigUserSet;
	}
 
	ASSERT(pHdwrCnfg);
	cleanDevice();
	m_nBoardID = pHdwrCnfg->m_nDeviceType;
	CMeBoardxjWifiOBxj* pBd = getDevice(true);
	if (!pBd) return false;
 
	m_nWorkMode = OPENBCI_DRVWORK_FINDHDWR;
	wifiSetup(pHdwrCnfg, pMegData);

	if (!detectDevices()) {
		AfxMessageBox(_T("Detect device failed?!"));
		return false;
	}


	if (!_02prepare2connectWifishield(pHdwrCnfg, NULL, pMegData, NULL)) {
  		AfxMessageBox(_T("connect Wifi to device failed ?!"));
		return false;
 	}

	m_nWorkMode = OPENBCI_DRVWORK_READY2READ;
	return true;


	//if (pExgDriver) {
	//	m_pExgDriver = pExgDriver;
	//} 

	//if (m_pExgDriver) {
	//	m_pExgDriver->_01findConnectHdwr(pHdwrCnfg, pFaceComs, pMegData);
	//}

}


int CFaceBoardShim09Acq::_02prepare2connectWifishield(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData, CExgDriverBciOpenxj* pExgDriver)
{
	if (pHdwrCnfg) {
		m_aDeviceConfigUserSet = pHdwrCnfg;
	} else {
		pHdwrCnfg = m_aDeviceConfigUserSet;
	}

	if (pMegData) {
		m_pMegData = pMegData;
	} else {
		pMegData = m_pMegData;
	}

	//assuming Wifi-shield has already been found;
	ASSERT((pHdwrCnfg) && (m_nBoardID == pHdwrCnfg->m_nDeviceType));
	if (!checkInitConfig(true, true, true)) return false;
	m_aDeviceConfigDetect->m_bIsValid = false;
	m_aDeviceConfigDetect->m_bIsEnabled = false;
	m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FINDING;
	m_nWorkMode = OPENBCI_DRVWORK_FINDHDWR;
	m_bSearchDevice = true;


	prepare_session();
	CMeBoardxjWifiOBxj* pBd = getDevice(false);
	assert(pBd);
	strcpy(pHdwrCnfg->m_cIpAdress,pBd->m_paramB.ip_address.c_str());
	pHdwrCnfg->m_nPort = pBd->m_paramB.ip_port;
/* 	if (!pBd->m_pSocketServerTcp2Wifi) {
		CString s;
		s.Format(_T("Can't connect:%s %d "), CString(pHdwrCnfg->m_cIpAdress), pHdwrCnfg->m_nPort);
		AfxMessageBox(s);
		return false;
	}*/ 

	pBd->m_bDriverEnable = true;
 	m_aDeviceConfigDetect->m_bIsValid = true;
	m_aDeviceConfigDetect->m_bIsEnabled = true;
 	m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FOUND;
	m_nWorkMode = OPENBCI_DRVWORK_READY2READ;
 
	m_bSearchDevice = false;

	return true;
			//AfxMessageBox(_T("Detect device failed?!"));
	//if (pExgDriver) {
	//	m_pExgDriver = pExgDriver;
	//}

	//if (m_pExgDriver) {
	//	m_pExgDriver->_02prepare2connectWifishield(pHdwrCnfg, pCom, pMegData);
	//}

}


int CFaceBoardShim09Acq::_03makeAcgSns()
{
	//assuming com, devices and Geom have already been initialized,
	CMeBoardxj* pDvcBd = getDevice(false); 
	if (!pDvcBd) return false;

	assert(m_aDeviceConfigAct);
	assert(pDvcBd);

	// check if its the correct device
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			{
				if (!m_pWifiCytonDaisy) {
					m_pWifiCytonDaisy = new CMeBoardxjWifiOBxjCytonDaisy();
					if (!m_pWifiCytonDaisy) return false;
				}
 				return m_pWifiCytonDaisy->makeAcgSns();
			}
			break;
		case   HDWR_WIFI_OPENBCI_CYTON:
			{
				if (!m_pWifiCyton) {
					m_pWifiCyton = new CMeBoardxjWifiOBxjCyton();
					if (!m_pWifiCyton) return false;
				}
				return m_pWifiCyton->makeAcgSns();
			}
			break;
		default:
			break;
	}

	return NULL;

}


int CFaceBoardShim09Acq::_09CheckInitTrlChn(CMeAcqDataxj* pMegData, bool bRecord)
{
	if (pMegData) {
		m_pMegData = pMegData;
	}
	assert(m_pMegData);
	CMeBoardxj* pDvcBd = getDevice(false);
	if (!pDvcBd) return false;
	assert(pDvcBd);
	assert(m_aDeviceConfigAct);

	//assuming com, devices and Geom have already been initialized,
	if ((!pDvcBd) || (!m_aDeviceConfigAct) || (!m_pMegData)) {
		return false;
	}

	// check if its the correct device
	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			{
				if (!m_pWifiCytonDaisy) {
					m_pWifiCytonDaisy = new CMeBoardxjWifiOBxjCytonDaisy();
					if (!m_pWifiCytonDaisy) return false;
				}
				return m_pWifiCytonDaisy->acgSns2chnl(m_pMegData, -1, -1, bRecord);
			}
			break;
		case   HDWR_WIFI_OPENBCI_CYTON:
			{
				if (!m_pWifiCyton) {
					m_pWifiCyton = new CMeBoardxjWifiOBxjCyton();
					if (!m_pWifiCyton) return false;
				}
				return m_pWifiCyton->acgSns2chnl(m_pMegData, -1, -1, bRecord);
			}
			break;
		default:
			break;
	}
   
	return false;
}


int CFaceBoardShim09Acq::manageAcqInitInfo(bool bKeep)
{
	if (m_aDeviceConfigAct) {
		m_aDeviceConfigAct->m_sSectionHdwrModel = MEACQMANAGE_DRIVER_OPENBCI;
		return m_aDeviceConfigAct->manageInitInfo(bKeep);
	}
	return false;
}


int CFaceBoardShim09Acq::AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
{
	if (pStimTrig) {
		m_pStimTrigxj = pStimTrig;
	}
	if (pMeAcqData) {
		m_pMegData = pMeAcqData;
	}
	if (pTrial) {
		m_pMDTrial = pTrial;
	}

	assert(m_pMegData);
	assert(m_pMDTrial);

	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false); 
	ASSERT(pDvcBd);
	if (!pDvcBd) return NULL;

	if (!is_prepared()) {
		if (!prepare_session()) {
			return false;
		}
	}
 
	//configure channels
	if (!pDvcBd->m_bInitialized) {//IsConfigured()) {
		TRACE("Wifi shield has not been found and connected?! \n");
		return false;
	}
 
	if (OPENBCI_DRVWORK_READSNSSTAT == m_nWorkMode) {
		m_bStopReadStatus = true;
		Sleep(1000);
		if ((OPENBCI_DRVWORK_READY2READ != m_nWorkMode) ||
			(m_pWiThreadReadSnsStat)) {
			AfxMessageBox(_T("Please stop reading sensor-status!"));
			return false;
		}
	}

	m_pWnThOpenBciMonit = AfxBeginThread(&acqWifiOpenBciMonit, this);

	// start data receive thread

	assert(m_tAcqTime);
	m_tAcqTime->start();

	return true;
}

int CFaceBoardShim09Acq::AcqRecord(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
{

	if (pStimTrig) {
		m_pStimTrigxj = pStimTrig;
	}
	if (pMeAcqData) {
		m_pMegData = pMeAcqData;
	}
	if (pTrial) {
		m_pMDTrial = pTrial;
	}

	assert(m_pMegData);
	assert(m_pMDTrial);
	CMeBoardxjWifiOBxj* pDvcBd = getDevice(false);
	ASSERT(pDvcBd);
	if (!pDvcBd) return NULL;

	if (!is_prepared()) {
		if (!prepare_session()) {
			return false;
		}
	}

	//configure channels
	if (!pDvcBd->m_bInitialized) {//IsConfigured()) {
		TRACE("Wifi shield has not been found and connected?! \n");
		return false;
	}

	if (OPENBCI_DRVWORK_READSNSSTAT == m_nWorkMode) {
		m_bStopReadStatus = true;
		Sleep(1000);
		if ((OPENBCI_DRVWORK_READY2READ != m_nWorkMode) ||
			(m_pWiThreadReadSnsStat)) {
			if (IDYES == AfxMessageBox(_T("Reading sensor-status in progress, Stop it?"), MB_YESNO)) {
				m_bStopReadStatus = true;
			};
			return false;
		}
	}
	m_pWnThOpenBciRecord = AfxBeginThread(&acqWifiOpenBciRecord, this);

	// start data receive thread

	assert(m_tAcqTime);
	m_tAcqTime->start();

	return true;
}


int CFaceBoardShim09Acq::AcqStop()
{
	m_bStopReadData = true;
	if (NULL == getDevice(false)) return false;

	return true;
}
