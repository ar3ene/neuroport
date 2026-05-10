#include "pch.h"
#include "AdcPhCom1portctl.h"
#include "CDlgPolhemusConnectBsc.h"

CAdcPhCom1PortCtl::CAdcPhCom1PortCtl(void)
{

}

CAdcPhCom1PortCtl::~CAdcPhCom1PortCtl(void)
{

}

int CAdcPhCom1PortCtl::_01SerialPortCloseClean()
{
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->Disconnect();
		}
	}
	if (this->m_pDigitDataxj) {
		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	}
	return true;

	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (this->m_pDtc4Nd) {
	//		this->m_pDtc4Nd->portCloseClean();
	//		//this->m_pDtc4Nd->closeComDefORW();
	//		//delete this->m_pDtc4Nd;
	//		//this->m_pDtc4Nd = NULL;
	//	}		
	//	break;
	//case POLHEM_FASTRAK1999:
	//	if (this->m_pCom4Polhemus) {
	//		this->m_pCom4Polhemus->closeComDefORW();
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	if (this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq->closePorts();
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}


}

int CAdcPhCom1PortCtl::_08SerialPortCloseCleanReset()
{
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->Disconnect();
		}
	}
	if (this->m_pDigitDataxj) {
		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	}
	return true;
	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (this->m_pDtc4Nd) {
	//		if (this->m_pDtc4Nd->isReady4Read()) {
	//			this->m_pDtc4Nd->resetDigitTrackSystem();
	//		} else {
	//			if (!this->_02SerialPortOpenInit()) {
	//				return false;
	//			}
	//			this->m_pDtc4Nd->resetDigitTrackSystem();
	//		}
	//	}
	//	break;
	//case POLHEM_FASTRAK1999:
	//	if (this->m_pCom4Polhemus) {
	//		if (this->m_pCom4Polhemus->isSerialPortOpening()) {
	//			this->m_pCom4Polhemus->closeComDefORW();
	//			m_pCom4Polhemus->initializePolhemus();
	//			m_pCom4Polhemus->initReadOLPh();
	//		} else {
	//			if (!this->_02SerialPortOpenInit()) {
	//				return false;
	//			}
	//			m_pCom4Polhemus->initializePolhemus();
	//			m_pCom4Polhemus->initReadOLPh();
	//		}
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	if (this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq->reset4read();
	//		if (!m_pFacePhmAcq->isOpenReading()) {
	//			return false;
	//		}
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}

	//clean();//shall we;

}

int CAdcPhCom1PortCtl::_02SerialPortOpenInit()
{
	checkInit(m_pDlgAcqParent);
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->Connect();
		}
	}
	if (this->m_pDigitDataxj) {
		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	}
	return true;
	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	ASSERT(this->m_pDtc4Nd);
	//	if (m_pDtc4Nd->isReady4Read()) {
	//		this->_04serialPortStopReading();
	//	}
	//	this->m_pDtc4Nd->initDigiTracker();
	//	break;
	//case POLHEM_FASTRAK1999:
	//	ASSERT(m_pCom4Polhemus);
 //		if (this->m_pCom4Polhemus) {
	//		this->m_pCom4Polhemus->openComORW(m_sPortName);
	//		this->m_pCom4Polhemus->setComParmDefault();
	//		this->m_pCom4Polhemus->initializePolhemus();
	//		this->m_pCom4Polhemus->initReadOLPh();//new handle;
	//		   //ASSERT(this->m_hSerialPortReadHandle);
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	ASSERT(m_pFacePhmAcq);
	//	if (this->m_pFacePhmAcq) {
	//		if (!m_pFacePhmAcq->initOpen4Read()) {
	//			return false;
	//		}
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}

	//return true;
}


int CAdcPhCom1PortCtl::_03SerialPortSetting()
{
	checkInit(m_pDlgAcqParent);
 	if (this->m_pDigitDataxj) {
		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_OPENPH;//for display;
	}

	return true;

	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (this->m_pDtc4Nd) {
	//		this->m_pDtc4Nd->setupSerialPort();
	//	} else {
	//		if (this->m_pDigitDataxj) {
	//			m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	//		}
	//		ASSERT(false);
	//		::AfxMessageBox(_T("Serial port   is NULL"));
	//		return false;
	//	}

	//	break;
	//case POLHEM_FASTRAK1999:
	//	if (!this->m_pCom4Polhemus) {
	//		this->m_pCom4Polhemus = new CSerialPortxjx();
	//	}
	//	if (this->m_pCom4Polhemus) {
	//		this->m_pCom4Polhemus->showSerialPortSetDlg();
	//	} else {
	//		if (this->m_pDigitDataxj) {
	//			m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	//		}
	//		ASSERT(false);
	//		::AfxMessageBox(_T("Polhemus controlling dill is NULL"));
	//		return false;
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	if (!this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq = new CFacePolhemusAcqxj();
	//	}
	//	if (this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq->showDlgPhCntPro();
	//	} else {
	//		if (this->m_pDigitDataxj) {
	//			m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	//		}
	//		ASSERT(false);
	//		::AfxMessageBox(_T("Polhemus controlling dill is NULL"));
	//		return false;
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}	
	

}
int CAdcPhCom1PortCtl::_04serialPortStopReading()
{
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->StopCapture();
			pDlgPhmCnt->StopCont();
			pDlgPhmCnt->stopSockExport();
			pDlgPhmCnt->StopStyPno();
		}
	}
 	return true;

	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (this->m_pDtc4Nd) {
	//		this->m_pDtc4Nd->digiTrackStop();
	//	}
	//	break;
	//case POLHEM_FASTRAK1999:
 //		if (this->m_pCom4Polhemus) {
	//		this->m_pCom4Polhemus->stopCurrentReading();
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	if (this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq->stopReading();
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}

}


int CAdcPhCom1PortCtl::_06SerialPortReadyForRead(void)
{
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->StopCapture();
			pDlgPhmCnt->StopCont();
			pDlgPhmCnt->stopSockExport();
			pDlgPhmCnt->StopStyPno();
		}
	}
	return false;
	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (this->m_pDtc4Nd) {
	//		return this->m_pDtc4Nd->isReady4Read();
	//		/*
	//		if(this->m_pDtc4Nd->isSerialPortOpening()){
	//			if(!this->m_pDtc4Nd->purgeComRead()){
	//				if(!this->m_pDtc4Nd->clearReadErr()){
	//					::AfxMessageBox("error in prepare for clean reading!"));
	//					return false;
	//				}
	//			}
	//		}else{
	//			::AfxMessageBox("Is the Digital Device turn on?!"));
	//			return false;
	//		}*/
	//	} else {
	//		::AfxMessageBox(_T("Please open the port first!"));
	//		return false;
	//	}
	//	break;
	//case POLHEM_FASTRAK1999:
	//	if (this->m_pCom4Polhemus->isSerialPortOpening()) {
	//		if (!this->m_pCom4Polhemus->purgeComRead()) {
	//			if (!this->m_pCom4Polhemus->clearReadErr()) {
	//				::AfxMessageBox(_T("error in prepare for clean reading!"));
	//				return false;
	//			}
	//		}
	//	} else {
	//		::AfxMessageBox(_T("Is the Digital Device turn on?!"));
	//		return false;
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	if (!m_pFacePhmAcq) {
	//		m_pFacePhmAcq = new CFacePolhemusAcqxj();
	//		ASSERT(m_pFacePhmAcq);
	//		m_pFacePhmAcq->initOpen4Read();
	//	}
	//	if (this->m_pFacePhmAcq) {
	//		this->m_pFacePhmAcq->check4Reading();
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}

}



int CAdcPhCom1PortCtl::_07isReady4digit(void)
{	
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->StopCapture();
			pDlgPhmCnt->StopCont();
			pDlgPhmCnt->stopSockExport();
			pDlgPhmCnt->StartStyPno();
		}
	}
	if (this->m_pDigitDataxj) {
		if (!m_pDigitDataxj->m_nFiducialPt < 5) return false;
	}
	return true;
	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (!m_pCom4Polhemus)
	//	{
	//		return false;
	//	}
	//	break;
	//case POLHEM_FASTRAK1999:
	//	if (!this->m_pDtc4Nd) {
	//		return false;
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	if (!this->m_pFacePhmAcq) {
	//		return false;
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}
}

int CAdcPhCom1PortCtl::_09serialPortStartReading(int bStylusDrive)
{
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->Connect();
			pDlgPhmCnt->StopCapture();
			pDlgPhmCnt->StopCont();
			pDlgPhmCnt->stopSockExport();
			pDlgPhmCnt->StopStyPno();
		}
	}
	if(this->m_pDigitDataxj){
		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	}
	return true;
	//return false;
	//switch (this->m_uDigiTrackSystem) {
	//case AURORA_SYSTEM:
	//case POLARIS_SYSTEM:
	//case ACCEDO_SYSTEM:
	//	if (m_pDtc4Nd) {
	//		if (!this->m_pDtc4Nd->digiTrackStart()) {
	//			return false;
	//		}
	//	}
	//	break;
	//case POLHEM_FASTRAK1999:
	//	if (m_pCom4Polhemus) {
	//		if (!this->m_pCom4Polhemus->isSerialPortOpening()) {
	//			return false;
	//		}
	//	}
	//	break;
	//case POLHEM_FASTRAK2020:
	//	if (this->m_pFacePhmAcq) {
	//		if (bStylusDrive) {
	//			if (!m_pFacePhmAcq->checkInitStylusDriveData(m_pDlgAcqParent))return false;
	//		} else {
	//			if (!m_pFacePhmAcq->checkInitThreadRead())return false;
	//		}
	//	}
	//	break;
	//default:
	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
	//	return false;
	//}


}
