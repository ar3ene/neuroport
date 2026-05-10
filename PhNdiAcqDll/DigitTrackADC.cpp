#include "pch.h"
#include "digittrackadc.h"

CDigitTrackADC::CDigitTrackADC(void)
: m_pDigitDataxj(NULL)
, m_pDtc4Nd(NULL)
, m_pCom4Polhemus(NULL)
//, m_pFacePhmAcq(NULL)
,m_sPortName(_T("COM1"))
, m_uDigiTrackSystem(POLHEM_FASTRAK2020)
{

}

CDigitTrackADC::~CDigitTrackADC(void)
{
	clean();

}

int CDigitTrackADC::setRecordDataset(CDigitData9File* pDigitDataxj)
{
	if(pDigitDataxj){
		CDigitDataxj* pDD = (CDigitDataxj* )pDigitDataxj;
		this->m_pDigitDataxj = pDD;
		if(this->m_pDigitDataxj){
			this->m_pDigitDataxj->m_bReadingData = true;
		}
	}else{
		this->m_pDigitDataxj = NULL;
	}
	return true;
}


int CDigitTrackADC::checkInitCom4Polhemus(int bDeleteOld)
{
	//
	if (bDeleteOld) {
		if (m_pCom4Polhemus) {
			delete m_pCom4Polhemus;
			m_pCom4Polhemus = NULL;
		}
	}

	if (!m_pCom4Polhemus) {
		m_pCom4Polhemus = new CSerialPortxjx();
		if (!m_pCom4Polhemus) {
			AfxMessageBox(_T("Initialize serial port for Polhemus failed "));
			return false;
		}
	}
 
	return true;
}

// 
//int CDigitTrackADC::checkInitUsbCom4Polhemus(int bDeleteOld)
//{
//	//
//	if (bDeleteOld) {
//		if (m_pFacePhmAcq) {
//			delete m_pFacePhmAcq;
//			m_pFacePhmAcq = NULL;
//		}
//	}
//
//	if (!m_pFacePhmAcq) {
//		m_pFacePhmAcq = new CFacePolhemusAcqxj();
//		if (!m_pFacePhmAcq) {
//			AfxMessageBox(_T("Initialize serial port for Polhemus failed "));
//			return false;
//		}
//	}
// 
//	return true;
//}

int CDigitTrackADC::checkInitCom4ND(int bDeleteOld)
{
	if (bDeleteOld) {
		if (m_pDtc4Nd) {
			delete m_pDtc4Nd;
			m_pDtc4Nd = NULL;
		}
	}

	if (!m_pDtc4Nd) {
		m_pDtc4Nd = new CDigTrkCommandHandlxj();
		if (!m_pDtc4Nd) {
			AfxMessageBox(_T("Initialize serial port for Polhemus failed "));
			return false;
		}
	}

	return true;
}


int CDigitTrackADC::cleanPortND()
{
	if (m_pDtc4Nd) {
		m_pDtc4Nd->portCloseClean();
		delete m_pDtc4Nd;
		m_pDtc4Nd = NULL;
	}

	return true;
}

int CDigitTrackADC::cleanPortPohemus()
{
	if (m_pCom4Polhemus) {
		m_pCom4Polhemus->closeComDefORW();
		delete m_pCom4Polhemus;
		m_pCom4Polhemus = NULL;
	}

	return true;
}

//int CDigitTrackADC::cleanUsbComPohemus()
//{
//	if (m_pFacePhmAcq) {
//		m_pFacePhmAcq->closePorts();
//		delete m_pFacePhmAcq;
//		m_pFacePhmAcq = NULL;
//	}
//
//	return true;
//}


int CDigitTrackADC::checkInit()
{
	switch (this->m_uDigiTrackSystem) {
	case AURORA_SYSTEM:
	case POLARIS_SYSTEM:
	case ACCEDO_SYSTEM:
		return this->checkInitCom4ND(false);
		break;
	case POLHEM_FASTRAK1999:
 		return this->checkInitCom4Polhemus(false);
		break;
	//case POLHEM_FASTRAK2020:
	//	return checkInitUsbCom4Polhemus(false);
	//	//if (!m_pFacePhmAcq) {
	//	//	m_pFacePhmAcq = new CFacePolhemusAcqxj();
	//	//	if (!m_pFacePhmAcq) {
	//	//		AfxMessageBox(_T("Initialize Polhemus port failed "));
 //	//			return false;
	//	//	}
 //	//	  }
 		break;
	default:
		::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
		return false;
	}
	return false;
}


int CDigitTrackADC::clean()
{
	cleanPortND();
	cleanPortPohemus();
	//cleanUsbComPohemus();

	return true;
}
