// CFacePolhemusAcq.cpp : implementation file
//

#include "pch.h"
#include "CFacePolhemusAcq.h"

CAdcPhComxj* CFacePolhemusAcq::m_pDigitalTrackADCxj = NULL;
//CAdcPhUsbComxj* CFacePolhemusAcq::m_pPhUsb2Fstrk =NULL;
int CFacePolhemusAcq::m_nPhUsbFstrk = true;

CFacePolhemusAcq::CFacePolhemusAcq()
{
}

CFacePolhemusAcq::~CFacePolhemusAcq()
{


}
//
//
//int CFacePolhemusAcq::closePorts()
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		pPhCnBsc->Disconnect();
//	}
//	return true;
//}
//
//
//int CFacePolhemusAcq::reset4read()
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		pPhCnBsc->Disconnect();
//		pPhCnBsc->Connect();
//	}
//	return true;
//}
//
//
//int CFacePolhemusAcq::initOpen4Read()
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		pPhCnBsc->Connect();
//		return pPhCnBsc->m_bCnxReady;
//	}
//	return false;
//}
//
//
//int CFacePolhemusAcq::stopReading()
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		pPhCnBsc->StopStyPno();
//	}
//	return true;
//}
//
//
//int CFacePolhemusAcq::check4Reading()
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		pPhCnBsc->StartStyPno();
//	}
//	return true;
//}
//
//
//int CFacePolhemusAcq::isOpenReading()
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		return pPhCnBsc->m_bCnxReady;
//	}
//	return false;
//}
//
//
//int CFacePolhemusAcq::readOnePnoBuf(CLxyzRxyz& poq, CPhRxxFloatSet& rxxFloatSet, CString& sData)
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		return pPhCnBsc->readOnePnoBuf(poq, rxxFloatSet, sData);
//	}
//	return false;
//}
//
//
//int CFacePolhemusAcq::checkInitThreadRead()
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		pPhCnBsc->m_pDlgParent = NULL; //disreference;
//		 pPhCnBsc->Connect();
//		 pPhCnBsc->StopCapture();
//		 pPhCnBsc->StopCaptureTimer();
//		 pPhCnBsc->StopCont();
// 		 pPhCnBsc->StopStyPno();
//		 return true;
//	}
//	return false;
//}
//
//
//int CFacePolhemusAcq::checkInitStylusDriveData(CDialog* pDlgParent)
//{
//	if (!m_pDlgPhmsCnctBsc) return false;
//	CDlgPolhemusConnectBsc* pPhCnBsc = (CDlgPolhemusConnectBsc*)m_pDlgPhmsCnctBsc;
//	if (pPhCnBsc) {
//		pPhCnBsc->Connect();
//		pPhCnBsc->StopCapture();
//		pPhCnBsc->StopCaptureTimer();
//		pPhCnBsc->StopCont();
//		pPhCnBsc->StartStyPno();
//		return true;
//	}
//	return false;	 
//}
