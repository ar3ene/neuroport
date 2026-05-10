#include "stdafx.h"
#include "ExgDriverBciOpen09Acq.h"

UINT acqMeOpenBciMonit(LPVOID pParam)
{
	//
	CExgDriverBciOpen09Acq *pBciOpen = (CExgDriverBciOpen09Acq *)pParam;
	ASSERT(pBciOpen);

	pBciOpen->amPostMessage(WMU_MEACQ_START,0,0);// = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_MONITORING;

	switch (pBciOpen->m_nReadStreamMode) {
		case READSTREAM0FAST:
			pBciOpen->s0ReadStream();
			break;
		case READSTREAM1BASIC:
			pBciOpen->s1ReadStream();
			break;
		case READSTREAM2STD:
			pBciOpen->s2ReadStream();
			break;
		case READSTREAM3PROF:
			pBciOpen->s3ReadStream();
			break;
		default:
			assert(false);
			break;
	}

	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_MONITORDONE;
	pBciOpen->m_pWnThOpenBciMonit = NULL;
	pBciOpen->amPostMessage(WMU_MEACQ_STOP,0,0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	AfxEndThread(0);

	return 0;
}

UINT acqMeOpenBciRecord(LPVOID pParam)
{
	//
	CExgDriverBciOpen09Acq *pBciOpen = (CExgDriverBciOpen09Acq *)pParam;
	ASSERT(pBciOpen);

	pBciOpen->amPostMessage(WMU_MEACQ_START,0,0);// = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_RECORDING;

	switch (pBciOpen->m_nReadStreamMode) {
		case READSTREAM0FAST:
			pBciOpen->s0ReadStream();
			break;
		case READSTREAM1BASIC:
			pBciOpen->s1ReadStream();
			break;
		case READSTREAM2STD:
			pBciOpen->s3ReadStream();
			//pBciOpen->s2ReadStream();	 //there is a bug
			break;
		case READSTREAM3PROF:
			pBciOpen->s3ReadStream();
			break;
		default:
			assert(false);
			break;
	}

	pBciOpen->m_nAcqStage = OPENBCI_ACQ_STAGE_RECORDDONE;
	pBciOpen->m_pWnThOpenBciRecord = NULL;
	pBciOpen->amPostMessage(WMU_MEACQ_STOP,0,0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	AfxEndThread(0);

	return 0;
}


CExgDriverBciOpen09Acq::CExgDriverBciOpen09Acq()
{
}


CExgDriverBciOpen09Acq::~CExgDriverBciOpen09Acq()
{
	cleanDevice();

}



CNeuromoreArray<CAcqChnlGeomxj*>* CExgDriverBciOpen09Acq::getHdwrAcg()
{
	if (!m_pDeviceBci) return NULL;

	return &m_pDeviceBci->m_chnlGeomAry;
}

int CExgDriverBciOpen09Acq::_01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData)
{
	if (pHdwrCnfg) {
		m_aDeviceConfigUserSet = pHdwrCnfg;
	} else {
		pHdwrCnfg = m_aDeviceConfigUserSet;
	}
	if (pFaceComs) {
		m_pFaceMegSerialPort = pFaceComs;
	} else {
		pFaceComs = m_pFaceMegSerialPort;
	}
	if (pMegData) {
		m_pMegData = pMegData;
	} else {
		pMegData = m_pMegData;
	}

	cleanDevice();
	m_nWorkMode = OPENBCI_DRVWORK_FINDHDWR;
	if (!DetectDevices()) {
		return false;
	}
	if ((m_pCom2openBci) && (m_pDeviceBci)) {
		m_nWorkMode = OPENBCI_DRVWORK_READY2READ;
		return true;
	} else {
		AfxMessageBox(_T("Detect device failed?!"));
		return false;
	}

	return false;

	//m_aDeviceConfigUserSet = pHdwrCnfg;
	//m_pFaceMegSerialPort = pFaceComs;
	//m_pMegData = pMegData;

}

int CExgDriverBciOpen09Acq::_02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData)
{
	if (pHdwrCnfg) {
		m_aDeviceConfigUserSet = pHdwrCnfg;
	} else {
		pHdwrCnfg = m_aDeviceConfigUserSet;
	}
	if (pCom) {
		m_pCom2openBci = pCom;
	} else {
		pCom = m_pCom2openBci;
	}
	if (pMegData) {
		m_pMegData = pMegData;
	} else {
		pMegData = m_pMegData;
	}


	//if (m_bRuning == false && m_nDetectDeviceTime == false) return;
	if (!checkInitConfig(true, true, true)) return false;
	m_aDeviceConfigDetect->m_bIsValid = false;
	m_aDeviceConfigDetect->m_bIsEnabled = false;
	m_bSearchDevice = true;
	m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FINDING;
	m_nWorkMode = OPENBCI_DRVWORK_FINDHDWR;

	int nTryOld = m_nDetectDeviceRepeat;
	m_nDetectDeviceRepeat *= 3;
	int nR = detectDevice4com(pCom);
	m_nDetectDeviceRepeat = nTryOld;


	if (!nR) {
		CString s;
		s.Format(_T("Can't connect:%s->%s"), pCom->m_stCurrentPortName, pHdwrCnfg->m_sDeviceTypeName);
		AfxMessageBox(s);
	} else {
		// check for Create Device
		assert((m_aDeviceConfigDetect->m_bIsValid) && (m_aDeviceConfigDetect->m_bIsEnabled));
		assert((m_aDeviceConfigAct->m_bIsValid) && (m_aDeviceConfigAct->m_bIsEnabled));

		// create new open bci headset
		cleanDevice();
		m_pDeviceBci = static_cast<CExgDeviceBci*>(CreateDevice(m_aDeviceConfigAct->m_nDeviceType));//mDriver->
		assert(m_pDeviceBci);
		m_pDeviceBci->m_bDriverEnable = true;

		// configure device
		m_pDeviceBci->Configure(m_aDeviceConfigAct);
		registDriverInfo(true);

		m_bSearchDevice = false;

		if ((m_pCom2openBci) && (m_pDeviceBci)) {
			m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FOUND;
			m_nWorkMode = OPENBCI_DRVWORK_READY2READ;

			nR = true;
		} else {
			AfxMessageBox(_T("Detect device failed?!"));
			nR = false;
		}
	}

	m_bSearchDevice = false;

	return nR;
}

int CExgDriverBciOpen09Acq::_03makeAcgSns() //CHdwrConfigxj* pHdwrCnfg
{
	//assuming com, devices and Geom have already been initialized,
	assert(m_aDeviceConfigAct);
	assert(m_pDeviceBci);
	if ((!m_pDeviceBci) && (!m_aDeviceConfigAct)) {
		return false;
	}

	// check if its the correct device

	switch (m_aDeviceConfigAct->m_nDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			{
				CExgDeviceBciOpenCyton* pCyton = (CExgDeviceBciOpenCyton*)m_pDeviceBci;
				if (pCyton) {
					return pCyton->makeAcgSns(HDWR_COM_OPENBCI_CYTON);
				}
			}
			break;
		case HDWR_COM_OPENBCI_DAISY:
			{
				CExgDeviceBciOpenDaisy* pDaisy = (CExgDeviceBciOpenDaisy*)m_pDeviceBci;
				if (pDaisy) {
					return pDaisy->makeAcgSns(HDWR_COM_OPENBCI_DAISY);
				}
			}
			break;
		default:  /* shall not happen*/
			return NULL;
	}


	return false;
	//	return m_pDeviceBci->makeAcgSns();
}


int CExgDriverBciOpen09Acq::_09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord)
{
	if (pMegData) {
		m_pMegData = pMegData;
	}
	assert(m_pMegData);
	assert(m_pDeviceBci);
	assert(m_aDeviceConfigAct);

	//assuming com, devices and Geom have already been initialized,
	if ((!m_pDeviceBci) || (!m_aDeviceConfigAct) || (!m_pMegData)) {
		return false;
	}

	// check if its the correct device

	switch (m_aDeviceConfigAct->m_nDeviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			{
				CExgDeviceBciOpenCyton* pCyton = (CExgDeviceBciOpenCyton*)m_pDeviceBci;
				if (pCyton) {
					return pCyton->acgSns2chnl(m_pMegData, -1, -1, bRecord);
				}
			}
			break;
		case HDWR_COM_OPENBCI_DAISY:
			{
				CExgDeviceBciOpenDaisy* pDaisy = (CExgDeviceBciOpenDaisy*)m_pDeviceBci;
				if (pDaisy) {
					return pDaisy->acgSns2chnl(m_pMegData, -1, -1, bRecord);
				}
			}
			break;
		default:  /* shall not happen*/
			return NULL;
	}

	return false;
}


int CExgDriverBciOpen09Acq::setupAcg(CWnd* pView, CDialog* pDlgParent)
{
	if (m_pDeviceBci) {
		return 	m_pDeviceBci->setup(pView, pDlgParent);
	}
	return false;
}


int CExgDriverBciOpen09Acq::manageAcqInitInfo(int nKeep)
{
	if (m_aDeviceConfigAct) {
		m_aDeviceConfigAct->m_sSectionHdwrModel = MEACQMANAGE_DRIVER_OPENBCI;
		return m_aDeviceConfigAct->manageInitInfo(nKeep);
	}
	return false;
}


int CExgDriverBciOpen09Acq::AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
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
	assert(m_pDeviceBci);
	assert(m_pCom2openBci);

	//	// configure channels
	if (!m_pDeviceBci->IsConfigured()) {
	}

	if (!m_pCom2openBci->isOpen()) {
		return false;
	}
	if (OPENBCI_DRVWORK_READSNSSTAT == m_nWorkMode ){
		m_bStopReadStatus = true;
		Sleep(1000);
		if( (OPENBCI_DRVWORK_READY2READ != m_nWorkMode) ||
		   (m_pWiThreadReadSnsStat)) {
			AfxMessageBox(_T("Please stop reading sensor-status!"));
			return false;
		}
	}

	m_pWnThOpenBciMonit = AfxBeginThread(&acqMeOpenBciMonit, this);

	// start data receive thread

	assert(m_tAcqTime);
	m_tAcqTime->start();


	return true;
	//if (!ReadStream()) {
	//	return false;
	//}
	//bool success = Connect();
	//if (success) {
	//	return ReadStream();
	//}


	//return false;


	//return threadDeviceComStart();
}


int CExgDriverBciOpen09Acq::AcqRecord(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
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
	assert(m_pDeviceBci);
 	assert(m_pCom2openBci);
	//	// configure channels
	if (!m_pDeviceBci->IsConfigured()) {
	}

	if (!m_pCom2openBci->isOpen()) {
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
	m_pWnThOpenBciRecord = AfxBeginThread(&acqMeOpenBciRecord, this);

	// start data receive thread

	assert(m_tAcqTime);
	m_tAcqTime->start();

	return true;

	//if (!m_pCom2openBci->clearBuf()) return false;// clear();

	//if (0 == m_pCom2openBci->writeCmdUc1('b')) {// if (1 != m_pCom2openBci->writeCmdC("b", 1)) //writeCmdC("b", 1);
	//	m_pCom2openBci->traceComErr();
	//	return false;
	//}



	//// start data receive thread
	//if (!m_tAcqTime) {
	//	m_tAcqTime = new CNeuromoreTimerx();
	//	if (!m_tDetectTime) return false;
	//}
	//m_tAcqTime->start();

	//if (!ReadStream()) {
	//	return false;
	//}

	//if (pStimTrig) {
	//	m_pStimTrigxj = pStimTrig;
	//}
	//if (pMeAcqData) {
	//	m_pMegData = pMeAcqData;
	//}
	//if (pTrial) {
	//	m_pMDTrial = pTrial;
	//}

	//assert(m_pMegData);
	//assert(m_pMDTrial);
	//assert(m_pCom2openBci);
	//assert(m_pDeviceBci);


	//bool success = Connect();
	//if (success) {
	//	return ReadStream();
	//}
	//return false;
}


int CExgDriverBciOpen09Acq::AcqStop()
{
	m_bStopReadData = true;
	if (!m_pCom2openBci) return false;

	return true;

	//if (!m_pCom2openBci->writeCmdC("s", 1) == 1)
	//	return true;

	//return false;
}
