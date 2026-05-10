#include "stdafx.h"
#include "VirtMeSystemxj.h"
#include <timeapi.h>
#include "DlgSimulSignalSet.h"


UINT acqMeVirtMonit(LPVOID pParam)
{
	//
	CDriverVirtualxj *pVirtMeSyst = (CDriverVirtualxj *)pParam;
	ASSERT(pVirtMeSyst);
	pVirtMeSyst->amPostMessage(WMU_MEACQ_START, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	pVirtMeSyst->m_bStopMonit = false;

	pVirtMeSyst->makeWave4Monit();

	pVirtMeSyst->m_bStopMonit = true;
	pVirtMeSyst->m_pThread4Monit = NULL;
	pVirtMeSyst->amPostMessage(WMU_MEACQ_STOP, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;

	AfxEndThread(0);

	return 0;
 }

UINT acqMeVirtRecord(LPVOID pParam)
{
 
	//
	CDriverVirtualxj *pVirtMeSyst = (CDriverVirtualxj *)pParam;
	ASSERT(pVirtMeSyst);
	pVirtMeSyst->amPostMessage(WMU_MEACQ_START, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;
	pVirtMeSyst->m_bStopRecord = false;

	pVirtMeSyst->makeWave4Record();

	pVirtMeSyst->m_bStopRecord = true;
	pVirtMeSyst->m_pThread4Record = NULL;
	pVirtMeSyst->amPostMessage(WMU_MEACQ_STOP, 0, 0);// = OPENBCI_ACQ_STAGE_RECORDDONE;


	AfxEndThread(0);

	return 0;

	//
	//ASSERT((gm_uSampleRateSoft >= 1) && (gm_uSampleRateSoft <= READ_CIRCL));

	//preparing;
	//gm_nTimes = 0;
	//for (int mb = 0; mb<EEG_CX; mb++) { //the amplifier automatically refresh about 10 ms, 
	//	gm_pfBufferTemp[mb] = 0;//0
	//}

	//begin to record data;
	//float tb = ::timeGetTime();//
	//while (gm_bWatch) {
	//	//float t1= ::timeGetTime();
	//	//read data;
	//	if (!ReadData(gm_hDevice, &pBReadBuffer[0], &uBReadSize)) {
	//		continue;
	//	}
	//	//read trig;
	//	if (gm_pSerialPortxj6trigx) {
	//		//gm_nTrig = gm_pSerialPortxj6trigx->readTriggerNumber();
	//		//TRACE("Acq read trig:%d \n", gm_nTrig);
	//		gm_nTrig = gm_pSerialPortxj6trigx->getTriggerNumber();
	//		//gm_nTrig = gm_pSerialPortxj6trigx->getTriggerNumberX();
	//	}

	//	float t2 = ::timeGetTime();//
	//	//add time and trigger;
	//	float tc = t2 - tb;//current recording time position;
	//	//float tt = (t2 - t1)/(float)gm_uSampleRateSoft;//time width;
	//	//	ASSERT((uBReadSize/EEG_CN_NP) >= gm_uSampleRateSoft);
	//	//	TRACE("time:%f\n", tc);//, tt);
	//	//if(gm_pfBBuffer){
	//	for (int s = 0; s < gm_uSampleRateSoft; s++) {
	//		int i = 0;
	//		gm_pfBBuffer[s*EEG_CX + i] = tc + s;// + tt*s;//time channel;
	//		i++;
	//		gm_pfBBuffer[s*EEG_CX + i] = gm_nTrig;//trigger channel;
	//		i++;
	//		for (int c = 0; c < EEG_CN_NP; c++) {
	//			gm_pfBBuffer[s*EEG_CX + i] = pBReadBuffer[s*EEG_CN_NP + c];
	//			i++;
	//		}
	//	}
	//	pView->drawProcessData();
	//	//}
	//}

	////...
	//pView->drawEndDataRecord();



}

CDriverVirtualxj::CDriverVirtualxj()
	: m_pDlgSimulSignlSet(NULL)
{
}


CDriverVirtualxj::~CDriverVirtualxj()
{
	if (this->m_pDlgSimulSignlSet) {
		delete this->m_pDlgSimulSignlSet;
		this->m_pDlgSimulSignlSet = NULL;
	}

	cleanDevice();
}


int CDriverVirtualxj::AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
{
	if (NULL == pStimTrig) {
		if (m_pHdwr) {
			pStimTrig = m_pHdwr->m_pStimTrig;
		}
	}
	m_pStimTrigxj = pStimTrig;

	if (pMeAcqData) {
		m_pMegData = pMeAcqData;
	}
	if (pTrial) {
		m_pMDTrial = pTrial;
	}

	m_pThread4Monit = AfxBeginThread(&acqMeVirtMonit, this);

	return true;

	//__int64 nSmpAcq = 0;
	//m_bStop = false;
	//do {

	//	acqCosineWave(m_ppData, m_nChnl, m_nAcqSmp, nSmpAcq);

	//	if (m_pView) {
	//		m_pView->SendMessage(WMU_MEACQ_INIT, (WPARAM)m_ppData, m_nAcqSmp);
	//	}

	//}while(!m_bStop);

	//return true;
}


int CDriverVirtualxj::AcqRecord(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView)
{
	if (NULL == pStimTrig) {
		if (m_pHdwr) {
			pStimTrig = m_pHdwr->m_pStimTrig;
		}
	}
	m_pStimTrigxj = pStimTrig;

	if (pMeAcqData) {
		m_pMegData = pMeAcqData;
	}
	if (pTrial) {
		m_pMDTrial = pTrial;
	}

	m_pThread4Record = AfxBeginThread(&acqMeVirtRecord, this);

	return true;
	//__int64 nSmpAcq = 0;
	//m_bStop = false;
	//do {

	//	acqCosineWave(m_ppData, m_nChnl, m_nAcqSmp, nSmpAcq);

	//	if (m_pView) {
	//		m_pView->SendMessage(WMU_MEACQ_INIT, (WPARAM)m_ppData, m_nAcqSmp);
	//	}

	//}while(!m_bStop);

	//return true;
}


int CDriverVirtualxj::AcqStop()
{
	m_bStopMonit = true;
	m_bStopRecord = true;

	return true;
}


int CDriverVirtualxj::setupSimulSgnl(CWnd* pView)
{
	//show the dialoge;
	CDlgSimulSignalSet *pSPmt;
	if (!this->m_pDlgSimulSignlSet) {
		pSPmt = new CDlgSimulSignalSet();
		pSPmt->Create(IDD_DLG_SIMULATE_SIGNAL_SETTING);
		this->m_pDlgSimulSignlSet = pSPmt;
	} else {
		pSPmt = (CDlgSimulSignalSet *)this->m_pDlgSimulSignlSet;
	}
	pSPmt->m_pVirtMeSystem = this;
	pSPmt->m_pView = CAcqDriver::getViewManager(); // g_pViewManager; //
 	pSPmt->ShowWindow(SW_SHOWNORMAL);
	pSPmt->_data2dlg();

 	return true;
}
