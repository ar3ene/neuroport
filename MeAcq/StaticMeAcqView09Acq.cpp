// StaticMeAcqView09Acq.cpp : implementation file
//

#include "pch.h"  
#include "MeAcq.h"
#include "StaticMeAcqView09Acq.h"


// CStaticMeAcqView09Acq

IMPLEMENT_DYNAMIC(CStaticMeAcqView09Acq, CStaticMeAcqView02Process)

CStaticMeAcqView09Acq::CStaticMeAcqView09Acq()
{

}

CStaticMeAcqView09Acq::~CStaticMeAcqView09Acq()
{
}


BEGIN_MESSAGE_MAP(CStaticMeAcqView09Acq, CStaticMeAcqView02Process)
END_MESSAGE_MAP()



// CStaticMeAcqView09Acq message handlers


int CStaticMeAcqView09Acq::startAcqMonit()
{
	//check intialization of ACQ
	int r = m_pFaceMeAcqxj->_09CheckInitTrlChn(m_pMegData, false);
	if (!r) {
		return false;
	}

	//set buffer
	if ((!m_pMegData) || (!m_pTrialAcq)) return false;
	return m_pFaceMeAcqxj->acqMonitor(NULL, m_pMegData, m_pTrialAcq, this, m_pDlgParent);

	//CStimTrigxj* pStimTrig = NULL;
	//if (m_pHdwInfo) {
	//	pStimTrig = m_pHdwInfo->m_pStimTrig;
	//}

}


int CStaticMeAcqView09Acq::startAcqRecord()
{
	//setup
	int r = m_pFaceMeAcqxj->_09CheckInitTrlChn(m_pMegData, true);
	if (!r) {
		return false;
	}	
	
	//check;
	ASSERT(m_pFaceMeAcqxj);
	ASSERT(m_pDlgSetupAcq);
	ASSERT(checkinitMegDataParam());
	if ((m_pDlgSetupAcq->m_sFileDir.IsEmpty()) ||
		(m_pDlgSetupAcq->m_sFileName.IsEmpty()) ||
		(m_pDlgSetupAcq->m_nDatasetID.IsEmpty())) {
		AfxMessageBox(_T("Please check and setup dataset ID, name and directory!"));
		return false;
	}
  	//check intialization of ACQ
	if (!m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please check and setup device first!"));
		return false;
	}
	CHardWareInfoxj* pHdwr = m_pFaceMeAcqxj->getHdwrDevice();
	if (!pHdwr) {
		AfxMessageBox(_T("Please check and setup hardware first!"));
		return false;
	}

	CMEGRecordInfoxj* pRcd = m_pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
	int nTrial = pRcd->m_nTrials;			ASSERT(nTrial >= 1);
	__int64 nSample = pRcd->m_nSamples;		  ASSERT(nSample >= 1);
 
	return m_pFaceMeAcqxj->acqStart(NULL, m_pMegData, m_pTrialAcq, this, m_pDlgParent);

 //  	int bInit = true;
	//if (nTrial != m_pMegData->getTotalTrial()) bInit = false;
	//if (nSample != m_pMegData->getTotalSample()) bInit = false;

	//CMeAcqTrialxj* pTrl =  m_pMegData->getTrialRecord(0);	   //at least one true;
	//if (!pTrl) bInit = false;

	//if ((0 != m_pMegData->m_sDirectory.Compare(m_pDlgSetupAcq->m_sFileDirDate)) ||
	//	(0 != m_pMegData->m_sFileName.Compare(m_pDlgSetupAcq->m_sFileName))){//not setup yet?
	//	m_pMegData->m_sDirectory = m_pDlgSetupAcq->m_sFileDirDate;
 //		m_pMegData->m_sFileName = m_pDlgSetupAcq->m_sFileName;
	//	bInit = false;
 //	}
	//if (!bInit) {
	//	int r = m_pFaceMeAcqxj->_09CheckInitTrlChn(m_pMegData, true);
	//	if (!r) {
	//		return false;
	//	}
	//}

 	//int r = m_pMegData->acqInitDataTrlChnlGeom4Record(m_pDlgSetupAcq->m_sFileDir, m_pDlgSetupAcq->m_sFileName, nTrial, nSample, &pHdwr->m_chnlGeomAry);

 //	//get dataset and trial ready;
	//m_pTrialRecord = m_pMegData->getTrialRecord(0);
	//m_pTrialRecord->m_nAcqState = ACQ_TRL_STATE_UNKNOWN;

}


int CStaticMeAcqView09Acq::stopAcq()
{
	if (m_pFaceMeAcqxj) {
		return m_pFaceMeAcqxj->acqStop();
	}
	return false;
}





int CStaticMeAcqView09Acq::storeAcq()
{
	m_pAcqDraw->acqEnDdraw();
	m_pMegData->saveDataset4Record();
	m_pTrialAcq = NULL;
	delete m_pTrialAcq;
	delete m_pMegData;
	m_pMegData = NULL;
	checkinitMegDataParam();

	return true;
}
