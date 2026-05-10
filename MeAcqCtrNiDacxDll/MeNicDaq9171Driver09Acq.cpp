#include "stdafx.h"
#include "MeNicDaq9171Driver09Acq.h"

UINT acqMeNicDaq9171Monit(LPVOID pParam)
{
	CMeNicDaq9171Driver09Acq *pBciOpen = (CMeNicDaq9171Driver09Acq *)pParam;
	ASSERT(pBciOpen);

	pBciOpen->amPostMessage(WMU_MEACQ_START, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_nAcqStage = NI9205DAQACQ_STAGE_MONITORING;

	switch (pBciOpen->m_nReadStreamMode) {
		case READSTREAM_READSMP1:
			pBciOpen->s0ReadNi32SC1();
			break;	
		case READSTREAM_READSMPN:
			pBciOpen->s0ReadNi32SCn();
			break;

		default:
			assert(false);
			break;
	}

	pBciOpen->m_nAcqStage = NI9205DAQACQ_STAGE_RECORDDONE;
	pBciOpen->m_pWnThOpenBciMonit = NULL;
	pBciOpen->amPostMessage(WMU_MEACQ_STOP, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	AfxEndThread(0);

	return 0;
}

UINT acqMeNicDaq9171Record(LPVOID pParam)
{
	//
	CMeNicDaq9171Driver09Acq *pBciOpen = (CMeNicDaq9171Driver09Acq *)pParam;
	ASSERT(pBciOpen);

	pBciOpen->amPostMessage(WMU_MEACQ_START, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_nAcqStage = NI9205DAQACQ_STAGE_RECORDING;

	switch (pBciOpen->m_nReadStreamMode) {
		case READSTREAM_READSMP1:
			pBciOpen->s0ReadNi32SC1();
			break;	
		case READSTREAM_READSMPN:
			pBciOpen->s0ReadNi32SCn();
			break;

		default:
			assert(false);
			break;
	}

	pBciOpen->m_nAcqStage = NI9205DAQACQ_STAGE_RECORDDONE;
	pBciOpen->m_pWnThOpenBciRecord = NULL;
	pBciOpen->amPostMessage(WMU_MEACQ_STOP, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	AfxEndThread(0);

	return 0;
}

CMeNicDaq9171Driver09Acq::CMeNicDaq9171Driver09Acq()
{

}
 
CMeNicDaq9171Driver09Acq::~CMeNicDaq9171Driver09Acq()
{

}
 
CNeuromoreArray<CAcqChnlGeomxj*>* CMeNicDaq9171Driver09Acq::getHdwrAcg()
{
	if (!m_pDeviceNi) return NULL;

	return &m_pDeviceNi->m_chnlGeomAry;
}


int CMeNicDaq9171Driver09Acq::manageAcqInitInfo(int nKeep)
{
	if (m_aDeviceConfigAct) {
		m_aDeviceConfigAct->m_sSectionHdwrModel = MEACQMANAGE_DRIVER_NI9205CDAQ9171;
		return m_aDeviceConfigAct->manageInitInfo(nKeep);
	}
}


CMeDeviceNI9205xj*  CMeNicDaq9171Driver09Acq::getDevice(int bInit)
{
	if (bInit) {
		if (!m_pDeviceNi) {
			m_pDeviceNi = new CMeDeviceNI9205xj();
		}
	}

	return m_pDeviceNi;
}


int CMeNicDaq9171Driver09Acq::_01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData)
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

	//*** NI card has no fixed device, 	user config = detected=act;
	ASSERT(pHdwrCnfg);
	//cleanDevice();
	checkInitConfig(true, true, true);
	(*m_aDeviceConfigAct) =(*m_aDeviceConfigDetect) = (*m_aDeviceConfigUserSet) =(*pHdwrCnfg);
	m_nDeviceType = pHdwrCnfg->m_nDeviceType;
	CMeDeviceNI9205xj* pBd = getDevice(true);
	if (!pBd) return false;
	pBd->configure(pHdwrCnfg);

	//
	m_nWorkMode = NI9205DAQDRVWORK_FINDHDWR;
 
	if (!detectDevice()) {
		if (IDNO == AfxMessageBox(_T("No NI Daq card/device connected? Continue?"), MB_YESNO)) {
			return false;
		}
	}


	if (!_02connectCom2Device(pHdwrCnfg, pMegData)) {
		AfxMessageBox(_T("connect Wifi to device failed ?!"));
		return false;
	}

	m_nWorkMode = NI9205DAQDRVWORK_READY2READ;
	return true;
	//if (!detectDevice2()) {
	//	AfxMessageBox(_T("Detect device failed?!"));
	//	return false;
	//}
}

int CMeNicDaq9171Driver09Acq::_02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData)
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
	ASSERT((pHdwrCnfg) && (m_nDeviceType == pHdwrCnfg->m_nDeviceType));
	if (!checkInitConfig(true, true, true)) return false;
	m_aDeviceConfigDetect->m_bIsValid = false;
	m_aDeviceConfigDetect->m_bIsEnabled = false;
	m_nAcqStage = NI9205DAQACQ_STAGE_HDWR_FINDING;
	m_nWorkMode = NI9205DAQDRVWORK_FINDHDWR;
	m_bSearchDevice = true;


	CMeDeviceNI9205xj* pBd = getDevice(true);
	if (!pBd) return false;

	pBd->m_bDriverEnable = true;
	m_aDeviceConfigDetect->m_bIsValid = true;
	m_aDeviceConfigDetect->m_bIsEnabled = true;
	m_nAcqStage = NI9205DAQACQ_STAGE_HDWR_FOUND;
	m_nWorkMode = NI9205DAQDRVWORK_READY2READ;

	m_bSearchDevice = false;

	return true;
}

int CMeNicDaq9171Driver09Acq::_03makeAcgSns()
{

	//assuming com, devices and Geom have already been initialized,
 	if (!m_pDeviceNi) return false;

	assert(m_aDeviceConfigAct);
	assert(m_pDeviceNi);
	int nChnl = m_pDeviceNi->makeAcgSns(m_nDeviceType);
	if (nChnl <= 0) {
		AfxMessageBox(_T("No channel created?!"));
		return 0;
	}

	if (!creatTask4PinChnlTimeClock(m_nDeviceType)) {
		AfxMessageBox(_T("Prepare card for channels failed?!"));
		return 0;
	}

	return nChnl;
}

int CMeNicDaq9171Driver09Acq::_09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord)
{
	if (pMegData) {
		m_pMegData = pMegData;
	}
	assert(m_pMegData);
 	if (!m_pDeviceNi) return false;

	assert(m_pDeviceNi);
	assert(m_aDeviceConfigAct);

	//assuming com, devices and Geom have already been initialized,
	if ((!m_pDeviceNi) || (!m_aDeviceConfigAct) || (!m_pMegData)) {
		return false;
	}

	// check if its the correct device
	if (m_pDeviceNi->acgSns2chnl(m_pMegData, -1, -1, bRecord)) {
		m_pMDTrial = m_pMegData->m_pTrialAcq;// getTrialxj(0);
		int n = m_pMDTrial->getTotalChannel();
		return true;
	} else {
		AfxMessageBox(_T("Creating Trial failed?!"));
		return false;
	}
}

int CMeNicDaq9171Driver09Acq::AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
{
	if (pStimTrig) {
		m_pStimTrigxj = pStimTrig;
	}
	if (pMeAcqData) {
		m_pMegData = pMeAcqData;
	}
	//if (pTrial) {
	//	m_pMDTrial = pTrial;
	//}
	//in the new version, all devices send data to m_pMegData->m_pTrialAcq
	//data recording,  monitor, or other functions just get the data from the m_pTrialAcq;
	m_pMDTrial == m_pMegData->m_pTrialAcq;// ASSERT();
 	assert(m_pMegData);
	assert(m_pMDTrial);

	ASSERT(m_pDeviceNi);
	if (!m_pDeviceNi) return NULL;

	int nChnl = m_pMDTrial->getTotalChannel(); ASSERT(nChnl > 0);
	int nChnlNiCardLink = checkDaqLinkChnl();	 ASSERT(nChnlNiCardLink > 0);
	if (nChnl < nChnlNiCardLink) {
		AfxMessageBox(_T("Channels in trial should more than DAQ pines?!"));
		return false;
	}

	//configure channels
	//if (!m_pDeviceNi->m_bInitialized) {//IsConfigured()) {
	//	TRACE("Wifi shield has not been found and connected?! \n");
	//	return false;
	//}

	if (NI9205DAQDRVWORK_READSNSSTAT == m_nWorkMode) {
		m_bStopReadStatus = true;
		Sleep(1000);
		if ((NI9205DAQDRVWORK_READY2READ != m_nWorkMode) ||
			(m_pWiThreadReadSnsStat)) {
			AfxMessageBox(_T("Please stop reading sensor-status!"));
			return false;
		}
	}

	m_pWnThOpenBciMonit = AfxBeginThread(&acqMeNicDaq9171Monit, this);

	// start data receive thread

	assert(m_tAcqTime);
	m_tAcqTime->start();

	return true;
}

int CMeNicDaq9171Driver09Acq::AcqStart(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
{
	if (pStimTrig) {
		m_pStimTrigxj = pStimTrig;
	}
	if (pMeAcqData) {
		m_pMegData = pMeAcqData;
	}
	//if (pTrial) {
	//	m_pMDTrial = pTrial;
	//}
	//in the new version, all devices send data to m_pMegData->m_pTrialAcq
	//data recording,  monitor, or other functions just get the data from the m_pTrialAcq;
	m_pMDTrial == m_pMegData->m_pTrialAcq;// ASSERT();
	assert(m_pMegData);
	assert(m_pMDTrial);

	ASSERT(m_pDeviceNi);
	if (!m_pDeviceNi) return NULL;


	int nChnl = m_pMDTrial->getTotalChannel(); ASSERT(nChnl > 0);
	int nChnlNiCardLink = checkDaqLinkChnl();	 ASSERT(nChnlNiCardLink > 0);
	if (nChnl < nChnlNiCardLink) {
		AfxMessageBox(_T("Channels in trial should more than DAQ pines?!"));
		return false;
	}


	//configure channels
	//if (!m_pDeviceNi->m_bInitialized) {//IsConfigured()) {
	//	TRACE("Wifi shield has not been found and connected?! \n");
	//	return false;
	//}

	if (NI9205DAQDRVWORK_READSNSSTAT == m_nWorkMode) {
		m_bStopReadStatus = true;
		Sleep(1000);
		if ((NI9205DAQDRVWORK_READY2READ != m_nWorkMode) ||
			(m_pWiThreadReadSnsStat)) {
			AfxMessageBox(_T("Please stop reading sensor-status!"));
			return false;
		}
	}

	m_pWnThOpenBciMonit = AfxBeginThread(&acqMeNicDaq9171Record, this);

	// start data receive thread

	assert(m_tAcqTime);
	m_tAcqTime->start();

	return true;
}

int CMeNicDaq9171Driver09Acq::AcqStop()
{
	m_bStopReadData = true;
	if (NULL == getDevice(false)) return false;

	return true;
}
