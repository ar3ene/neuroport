#include "pch.h" //stdafx.h"
#include "AdcPhCom.h"
#include "CDlgPolhemusConnectBsc.h"

CAdcPhCom::CAdcPhCom(void)
: m_pDigitDataxj(NULL)
//, m_pDtc4Nd(NULL)
//, m_pCom4Polhemus(NULL)
, m_pDlgPhmsCnctBsc(NULL)
,m_sPortName(_T("COM1"))
, m_uDigiTrackSystem(0) // POLHEM_FASTRAK2020)
{

}

CAdcPhCom::~CAdcPhCom(void)
{
	clean();

}

int CAdcPhCom::setRecordDataset(CDigitData9File* pDigitDataxj)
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
 
 
int CAdcPhCom::checkInit(CDialog* pDlgParent)
{

	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (!m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = new CDlgPolhemusConnectBsc();
		if (!pDlgPhmCnt) {
			AfxMessageBox(_T("CReate for Polhemus failed "));
			return false;
		}
		pDlgPhmCnt->Create(IDD_POLHEMUS_CONNECT_BSC);
		this->m_pDlgPhmsCnctBsc = pDlgPhmCnt;
	} else {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (!pDlgPhmCnt) return false;
	}
	ASSERT(pDlgPhmCnt);

	pDlgPhmCnt->m_pDlgParent = pDlgParent;
	pDlgPhmCnt->ShowWindow(SW_SHOW);

	return true;
}

int CAdcPhCom::clean()
{
	if (m_pDlgPhmsCnctBsc) {
		CDlgPolhemusConnectBsc* pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCnt) {
			pDlgPhmCnt->Disconnect();
		}
		delete m_pDlgPhmsCnctBsc;
		m_pDlgPhmsCnctBsc = NULL;
	}

	return true;
}


//int CAdcPhCom::checkInit()
//{
//		return checkInitUsbCom4Polhemus(false);
//	//switch (this->m_uDigiTrackSystem) {
//	//case AURORA_SYSTEM:
//	//case POLARIS_SYSTEM:
//	//case ACCEDO_SYSTEM:
//	//	return this->checkInitCom4ND(false);
//	//	break;
//	//case POLHEM_FASTRAK1999:
// //		return this->checkInitCom4Polhemus(false);
//	//	break;
//	//case POLHEM_FASTRAK2020:
//	//	return checkInitUsbCom4Polhemus(false);
//	//	//if (!m_pFacePhmAcq) {
//	//	//	m_pFacePhmAcq = new CFacePolhemusAcqxj();
//	//	//	if (!m_pFacePhmAcq) {
//	//	//		AfxMessageBox(_T("Initialize Polhemus port failed "));
// //	//			return false;
//	//	//	}
// //	//	  }
// //		break;
//	//default:
//	//	::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
//	//	return false;
//	//}
//	//return false;
//}


//int CAdcPhCom::clean()
//{
//	cleanUsbComPohemus();
//
//	return true;
//}
