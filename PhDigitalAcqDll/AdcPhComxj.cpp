#include "pch.h"
#include "AdcPhComxj.h"

CAdcPhComxj::CAdcPhComxj(void)
{
}

CAdcPhComxj::~CAdcPhComxj(void)
{
}

int CAdcPhComxj::setupDigitracker()
{	
	checkInit(m_pDlgAcqParent);

	//switch (m_uDigiTrackSystem) {
	//case  POLHEM_FASTRAK1999:
	//{
	//	if (!this->m_pCom4Polhemus) {
	//		this->m_pCom4Polhemus = new CSerialPortxjx();
	//		this->m_pCom4Polhemus->initSerialPort();
	//	}
	//	if (this->m_pCom4Polhemus) {
	//		this->m_pCom4Polhemus->showSerialPortSetDlg();
	//	}
	//}
	//break;
	//case POLHEM_FASTRAK2020:
	//	if (!this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq = new CFacePolhemusAcqxj();
	//	}
	//	if (this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq->showDlgPhCntBsc(m_pDlgAcqParent);
 //		}
	//	break;
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (!this->m_pDtc4Nd) {
	//		this->m_pDtc4Nd = new CDigTrkCommandHandlxj();
	//		this->m_pDtc4Nd->initDigiTracker();
	//	}
	//	if (this->m_pDtc4Nd) {
 //			this->m_pDtc4Nd->setupDigiTracker();
	//	}
	//	break;
	//default:
	//	AfxMessageBox(_T("Unsupported hardware!?"));
	//	return false;
	//	break;
	//}
 
	return true;
}
