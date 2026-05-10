#include "stdafx.h"
#include "FaceMeAcq06Acq.h"


CFaceMeAcq06Acq::CFaceMeAcq06Acq()
{
}


CFaceMeAcq06Acq::~CFaceMeAcq06Acq()
{
}


int CFaceMeAcq06Acq::acqMonitor(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView, CDialog* pDlgParent)
{
	
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			assert(m_pVirtMeSystem);
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->AcqMonit(pStimTrig, pMeAcqData, pTrial, pView);
 			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			assert(m_pBciOpenCom);
			if (m_pBciOpenCom) {
				m_pBciOpenCom->m_pDlgParent = pDlgParent;
				return m_pBciOpenCom->AcqMonit(pStimTrig, pMeAcqData, pTrial, pView);
 			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			assert(m_pBciOpenWifi);
			if (m_pBciOpenWifi) {
				m_pBciOpenWifi->m_pDlgParent = pDlgParent;
				return m_pBciOpenWifi->AcqMonit(pStimTrig, pMeAcqData, pTrial, pView);
 			}
			break;
		case ACQ_DRIVER_QUSPIN:
			assert(m_pQuSpinDriver);
			if (m_pQuSpinDriver) {
				m_pQuSpinDriver->m_pDlgParent = pDlgParent;
				return m_pQuSpinDriver->AcqMonit(pStimTrig, pMeAcqData, pTrial, pView);
 			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				m_pNIcDaqDriver->m_pDlgParent = pDlgParent;
				return m_pNIcDaqDriver->AcqMonit(pStimTrig, pMeAcqData, pTrial, pView);
 			}
			break;
		default:
			break;
	}
	return false;
}


int CFaceMeAcq06Acq::acqStart(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView, CDialog* pDlgParent)
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			assert(m_pVirtMeSystem);
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->AcqRecord(pStimTrig,pMeAcqData, pTrial, pView);
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			assert(m_pBciOpenCom);
			if (m_pBciOpenCom) {
				m_pBciOpenCom->m_pDlgParent = pDlgParent;
				return m_pBciOpenCom->AcqRecord(pStimTrig, pMeAcqData, pTrial, pView);
			}	
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				m_pBciOpenWifi->m_pDlgParent = pDlgParent;
				return m_pBciOpenWifi->AcqRecord(pStimTrig, pMeAcqData, pTrial, pView);
			}	
			break;	
		case ACQ_DRIVER_QUSPIN:
			assert(m_pQuSpinDriver);
			if (m_pQuSpinDriver) {
				m_pQuSpinDriver->m_pDlgParent = pDlgParent;
				return m_pQuSpinDriver->AcqStart(pStimTrig, pMeAcqData, pTrial, pView);
			}	
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				m_pNIcDaqDriver->m_pDlgParent = pDlgParent;
				return m_pNIcDaqDriver->AcqStart(pStimTrig, pMeAcqData, pTrial, pView);
			}
			break;
		default:
			break;
	}
	return false;
			//assert(m_pBciOpenWifi);
}


int CFaceMeAcq06Acq::acqStop()
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->AcqStop();
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				return m_pBciOpenCom->AcqStop();
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				return m_pBciOpenWifi->AcqStop();
			}
			break;	
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				return m_pQuSpinDriver->AcqStop();
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				return m_pNIcDaqDriver->AcqStop();
			}
			break;
		default:
			break;
	}
	return false;
}
