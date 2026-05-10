#include "stdafx.h"
#include "ExgDriverBciOpen.h"
//#include "NeuromoreDeviceOpenBci.h"
#include "ExgDeviceBciOpenDaisy.h"

CExgDriverBciOpen::CExgDriverBciOpen()
{
	m_nDriverType = ACQ_DRIVER_OPENBCICOM;
	m_sDriverName = "OpenBCI Driver";
 	m_tDetectTime = NULL;
 	
}


CExgDriverBciOpen::~CExgDriverBciOpen()
{
	//ASSERT(mSerialHandlerThreads.Size() == 0 && m_pDeviceBci.Size() == 0);

	//LogInfo("Destructing OpenBCI device driver ...");

	// remove event handler
	//CORE_EVENTMANAGER.RemoveEventHandler(this);

	// stop thread
	//if (mAutoDetectionThread != NULL)
	//	if (mAutoDetectionThread->IsSearching()) {
	//		mAutoDetection->Break();
	//		mAutoDetectionThread->Break();
	//		mAutoDetectionThread->Stop();
	//	}
	//delete mAutoDetection;
	//delete m_tDetectTime;
	//delete mAutoDetectionThread;

	// NOTE: devices and serial threads are usually removed by the device manager. We check this, maybe some something went wrong (e.g. we fucked up the order):
	//ASSERT(mSerialHandlerThreads.Size() == 0 && m_pDeviceBci.Size() == 0);

	//// stop and delete serial handler threads (in case some remain, which means the device manager did not call RemoveDevice())
	//const uint32 numThreads = mSerialHandlerThreads.Size();
	//for (uint32 i = 0; i < numThreads; ++i)
	//{
	//	mSerialHandlerThreads[i]->quit();
	//	mSerialHandlerThreads[i]->wait();
	//	mSerialHandlerThreads[i]->deleteLater();
	//}


	//LogDetailedInfo("OpenBCI device driver destructed");

}

CExgDeviceBci* CExgDriverBciOpen::CreateDevice(uint32 deviceType)
{
	// check if its the correct device

	switch (deviceType) {
		case HDWR_COM_OPENBCI_CYTON:
			m_dSampleRate = 250;
			setAcqIntvlTimer();
			return new CExgDeviceBciOpenCyton();
		case HDWR_COM_OPENBCI_DAISY:
			m_dSampleRate = 125;
			setAcqIntvlTimer();
			return new CExgDeviceBciOpenDaisy();
		default:  /* shall not happen*/
			return NULL;
	}
	//switch (deviceTypeID) {
	//	case HDWR_COM_OPENBCI_CYTON: 
	//		return new CExgDeviceBciOpenCyton();
	//	case HDWR_COM_OPENBCI_DAISY: 
	//		return new CExgDeviceBciOpenDaisy();
	//	default:  /* does not happen*/	return NULL;
	//}

}

int CExgDriverBciOpen::checkHdwrConfigUserset()
{
 	if (!m_aDeviceConfigUserSet) return false;

	// if device config is specified, just go with it
 	if ((HDWR_COM_OPENBCI_CYTON == m_aDeviceConfigUserSet->m_nDeviceType) ||
		(HDWR_COM_OPENBCI_DAISY == m_aDeviceConfigUserSet->m_nDeviceType)) {
		return  true;
	}
  
	return false;
}


int CExgDriverBciOpen::configSerialPortBsc(CMegSerialPortxj* pSp)
{
	if (!pSp) return false;
	//pSp->close();
	if (!pSp->isOpen()) {
		if (!pSp->openRW(pSp->m_stCurrentPortName, pSp->m_bOpenSyn, false)) return false;
	}

	DCB* pDcb = pSp->getDCB();
	if ((!pDcb) || (sizeof(DCB) != pDcb->DCBlength)) {
		return NULL;
	}
	//8-n-1
	pDcb->BaudRate = CBR_115200;
	pDcb->ByteSize = 8;
	pDcb->Parity = NOPARITY;
	pDcb->StopBits = ONESTOPBIT;

	////no software flow control;
	//pDcb->fOutX = false;
	//pDcb->fInX = false;

	////no hardware flow control;
	//pDcb->fOutxCtsFlow = false;
	//pDcb->fOutxDsrFlow = false;
	//pDcb->fDsrSensitivity = false;
	//pDcb->fRtsControl = RTS_CONTROL_DISABLE;
	//pDcb->fDtrControl = DTR_CONTROL_DISABLE;

	bool success = pSp->setDCB();
	if (!success)  return false;

	return success;
 }


int CExgDriverBciOpen::parseString2SnsStatus(CStringA& sDvsMsg, CAcqChnlGeomxj* pAcGeom)
{


	return true;
}
