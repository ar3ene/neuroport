#pragma once
#include "..\PhDigitalDataDll\DigitDataxj.h"
//#include "../PhDigitalAcqDll/CFacePolhemusAcqxj.h"
#include "..\PhDigitalAcqDll\CUsbComPhFastRakxj.h"




class AFX_EXT_CLASS CAdcPhUsbCom  
{
public:
	CAdcPhUsbCom();
	virtual ~CAdcPhUsbCom();
public:
	CDigitDataxj* m_pDigitDataxj;		//pohemus


	CDialog* m_pDlgAcqParent;
	CEdit* m_pEdtOutput;

protected:

public:

};

/*
 1. optimized for polhemus fastrak 2020

*/

 	//CFacePolhemusAcqxj* m_pFacePhmAcq;
	//int checkInit();
	//int clean();

   /*int CAdcPhUsbCom::cleanPhUsbComFace()
{
	if (m_pFacePhmAcq) {
		m_pFacePhmAcq->closePorts();
		delete m_pFacePhmAcq;
		m_pFacePhmAcq = NULL;
	}

	return true;
}


int CAdcPhUsbCom::checkInit()
{
 
	checkInitPhUsbComFastrak(false);
 
	return false;
}*/
//int checkInitPhUsbComFace(int bDeleteOld);
//int cleanPhUsbComFace();


//
//int CAdcPhUsbCom::clean()
//{
//	cleanPhUsbComFace();
//	cleanPhUsbComFastrak();
//	return true;
//}
// 
//int CAdcPhUsbCom::checkInitPhUsbComFace(int bDeleteOld)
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
