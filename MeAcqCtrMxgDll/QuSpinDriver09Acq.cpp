#include "stdafx.h"
#include "QuSpinDriver09Acq.h"

CWinThread* g_pWnThQuspinMonit = NULL;
UINT acqMeQuspinMonit(LPVOID pParam)
{
	//
	CQuSpinDriver09Acq *pQzfm = (CQuSpinDriver09Acq *)pParam;
	ASSERT(pQzfm);

	pQzfm->s0ReadStream();

	AfxEndThread(0);

	return 0;
}

CQuSpinDriver09Acq::CQuSpinDriver09Acq()
{
}


CQuSpinDriver09Acq::~CQuSpinDriver09Acq()
{
}



CNeuromoreArray<CAcqChnlGeomxj*>* CQuSpinDriver09Acq::getHdwrAcg()
{
	if (!m_pDeviceQuspin) return NULL;

	return &m_pDeviceQuspin->m_chnlGeomAry;
}

int CQuSpinDriver09Acq::_01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData)
{
	m_aDeviceConfigUserSet = pHdwrCnfg;
	m_pFaceMegSerialPort = pFaceComs;
	m_pMegData = pMegData;

	cleanDevice();

	if (!detectDevices()) {
		return false;
	}
	if ((m_aCom2sns.Size() > 0) && (m_pDeviceQuspin)) {
		return true;
	} else {
		AfxMessageBox(_T("Detect device failed?!"));
		return false;
	}

	return false;
}

int CQuSpinDriver09Acq::_02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData)
{
	CMegSerialPortxj*  pCom2quspin = getCom4Sns(m_nCom2SnsCrnt);
	if (!pCom2quspin) return false;
	if (m_pDeviceQuspin) {
		m_pDeviceQuspin->cleanSns();
	}

	m_aDeviceConfigUserSet = pHdwrCnfg;
	pCom2quspin = pCom;
	m_pMegData = pMegData;
	 
	QZFM4DTParamV1* pZfm = new QZFM4DTParamV1();
	if (!pZfm) return false;

	if (detectDevices4com(pCom, pZfm)) {
		m_aCom2sns.Add(pZfm);
		if (m_pDeviceQuspin) {
			m_pDeviceQuspin->addAcgSns(0, pZfm);  //just giving a pointer
		}
		return true;
	} else {
		delete pZfm;
		pZfm = NULL;

		CString s;
		s.Format(_T("Can't connect:%-s>%s"), pCom->m_stCurrentPortName, pHdwrCnfg->m_sDeviceTypeName);
		AfxMessageBox(s);
		return false;
	}

	return false;
}

int CQuSpinDriver09Acq::_03makeAcgSns() //CHdwrConfigxj* pHdwrCnfg
{
	//assuming com, devices and Geom have already been initialized,
	assert(m_aDeviceConfigAct);
	assert(m_pDeviceQuspin);
	if ((!m_pDeviceQuspin) && (!m_aDeviceConfigAct)) {
		return false;
	}

	if (m_pDeviceQuspin->makeAcgSns(HDWR_COM_QUSPIN_MAGSNS)) {
		return true;
	}
	return false;

}


int CQuSpinDriver09Acq::_09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord)
{
	if (pMegData) {
		m_pMegData = pMegData;
	}
	assert(m_pMegData);
	assert(m_pDeviceQuspin);
	assert(m_aDeviceConfigAct);

	//assuming com, devices and Geom have already been initialized,
	if ((!m_pDeviceQuspin) || (!m_aDeviceConfigAct) || (!m_pMegData)) {
		return false;
	}

	// check if its the correct device
	//ASSERT(IsDeviceSupported(m_aDeviceConfigAct->m_nDeviceType));

	switch (m_aDeviceConfigAct->m_nDeviceType) {
		case HDWR_COM_QUSPIN_MAGSNS:
			{
				if (m_pDeviceQuspin) {
					return m_pDeviceQuspin->acgSns2chnl(m_pMegData, -1, -1, bRecord);
				}
			}
			break;
		default:  /* shall not happen*/
			return NULL;
	}

	return false;
}


int CQuSpinDriver09Acq::setupAcg(CWnd* pView, CDialog* pDlgParent)
{
	if (m_pDeviceQuspin) {
		return 	m_pDeviceQuspin->setup(pView, pDlgParent);
	}
	return false;
}


int CQuSpinDriver09Acq::manageAcqInitInfo(int nKeep)
{
	if (m_aDeviceConfigAct) {
		m_aDeviceConfigAct->m_sSectionHdwrModel = MEACQMANAGE_DRIVER_QUSPIN;
		return m_aDeviceConfigAct->manageInitInfo(nKeep);
	}
	return false;
}


int CQuSpinDriver09Acq::AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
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
	assert(m_pDeviceQuspin);
	assert(m_aCom2sns.Size() > 0);

	// onfigure channels
	if (!m_pDeviceQuspin->m_bDriverEnable) return false;

	const int nTc = m_aCom2sns.Size();
	int nOpenCom = 0;
	for (int c = 0; c < nTc; c++) {
		if (m_aCom2sns[c]->pCom2Qzfm->isOpen()) {
			nOpenCom++;
		}
	}
	if (nOpenCom <= 0) {
		AfxMessageBox(_T("No Serial port is opend?!"));
		return false;
	}

	g_pWnThQuspinMonit = AfxBeginThread(&acqMeQuspinMonit, this);

	// start data receive thread
 	assert(m_tAcqTime);
	m_tAcqTime->start();


	return true;
 
}


int CQuSpinDriver09Acq::AcqStart(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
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
	assert(m_pDeviceQuspin);
 	assert(m_aCom2sns.Size()> 0);

	//	// configure channels
	if (!m_pDeviceQuspin->m_bDriverEnable) {
	}
	
	const int nTc = m_aCom2sns.Size();
	int nOpenCom = 0;
	for (int c = 0; c < nTc; c++) {
		if (m_aCom2sns[c]->pCom2Qzfm->isOpen()) {
			nOpenCom++;
		}
	}
	if (nOpenCom <= 0) {
		AfxMessageBox(_T("No Serial port is opend?!"));
		return false;
	}

	g_pWnThQuspinMonit = AfxBeginThread(&acqMeQuspinMonit, this);

	// start data receive thread

	assert(m_tAcqTime);
	m_tAcqTime->start();

	return true;
 	//	// clear buffers before sending / receiving the very first command

	//if (!m_pCom2quspin->isOpen()) {
	//	return false;
	//}
	//if (!m_pCom2quspin->clearBuf()) return false;// clear();

	//if (0 == m_pCom2quspin->writeCmdUc1('b')) {// if (1 != m_pCom2quspin->writeCharCommand("b", 1)) //writeCharCommand("b", 1);
	//	m_pCom2quspin->traceComErr();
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
	//assert(m_pCom2quspin);
	//assert(m_pDeviceQuspin);


	//bool success = Connect();
	//if (success) {
	//	return ReadStream();
	//}
	//return false;
}


int CQuSpinDriver09Acq::AcqStop()
{
	m_bStopRead = true;

	return true;

	//if (!m_pCom2quspin) return false;
	//if (!m_pCom2quspin->writeCharCommand("s", 1) == 1)
	//	return true;

	//return false;
}
