#include "stdafx.h"
#include "AcqDriver.h"

//
//int CAcqDriver::m_nAcqRecordType = ACQRCDTYPE_TIME_LIMIT;


CStatic* CAcqDriver::s_pViewManager = NULL;
CDialog* CAcqDriver::s_pDlgManager = NULL;

CRichInfoxj CAcqDriver::m_reDrvErr;
CRichInfoxj CAcqDriver::m_reDrvStat;
CRichInfoxj CAcqDriver::m_reDrvData;
int CAcqDriver::m_nSearchHdwrInbkgrnd = false;


CAcqDriver::CAcqDriver()
: m_nDriverType(ACQ_DRIVER_NOT_IMPLEMENT)
, m_nDriverID(0)
, m_aDeviceConfigUserSet(NULL)
, m_aDeviceConfigDetect(NULL)
, m_aDeviceConfigAct(NULL)
, m_sDriverName(_T("Driver"))
 
, m_nConnect2Device(0)
, m_sHdwrPortDevice(_T("Port?->Device?"))
{
	m_bEnable = true;
	m_bAutoDetectDevice = false;
	m_nDetectDeviceRepeat = DETECT_DEVICE_REPEAT;
	m_bSearchDevice = false;

	m_bAcqDeviceData = false;
	m_bBreak = false;

	m_tDetectTime = NULL;
 	m_tAcqTime = NULL;

	checkInitTimer(true, true);
}


CAcqDriver::~CAcqDriver()
{
	cleanConfig(true, true, true);
	cleanTimer(true, true);
 
	//m_aSupportedDeviceTypes.Clear();

	//m_pDlgManager = NULL;
	//m_pViewManager = NULL;

}
 
int CAcqDriver::checkInitConfig(int bUser, int bDetect, int bAct)
{
	if (bUser) {
		if (!m_aDeviceConfigUserSet) {
			m_aDeviceConfigUserSet = new CHdwrConfigxj();
			if (!m_aDeviceConfigUserSet) return false;
		}
	}

	if (bDetect) {
		if (!m_aDeviceConfigDetect) {
			m_aDeviceConfigDetect = new CHdwrConfigxj();
			if (!m_aDeviceConfigDetect) return false;
		}
	}

	if (bAct) {
		if (!m_aDeviceConfigAct) {
			m_aDeviceConfigAct = new CHdwrConfigxj();
			if (!m_aDeviceConfigAct) return false;
		}
	}

	return true;
}
 
int CAcqDriver::checkInitTimer(int bDetectDevice, int bRecord)
{
	if (bDetectDevice) {
		if (!m_tDetectTime) {
			m_tDetectTime = new CNeuromoreTimerx();
			if (!m_tDetectTime) return false;
		}
	}

	if (bRecord) {
		if (!m_tAcqTime) {
			m_tAcqTime = new CNeuromoreTimerx();
			if (!m_tAcqTime) return false;
		}
	}

	return true;
}
 
int CAcqDriver::cleanConfig(int bUser, int bDetect, int bAct)
{
	if (bUser) {
		if (m_aDeviceConfigUserSet) {
			delete m_aDeviceConfigUserSet;
			 m_aDeviceConfigUserSet=NULL;
		}
	}

	if (bDetect) {
		if (m_aDeviceConfigDetect) {
			delete m_aDeviceConfigDetect;
			m_aDeviceConfigDetect = NULL;
		}
	}

	if (bAct) {
		if (m_aDeviceConfigAct) {
			delete m_aDeviceConfigAct;
			 m_aDeviceConfigAct=NULL;
		}
	}

	return true;
}
 
int CAcqDriver::cleanTimer(int bDetectDevice, int bRecord)
{
	if (bDetectDevice) {
		if (m_tDetectTime) {
			delete m_tDetectTime;
			 m_tDetectTime=NULL;
		}
	}

	if (bRecord) {
		if (m_tAcqTime) {
			delete m_tAcqTime;
			 m_tAcqTime=NULL;
		}
	}

	return true;
}


CDialog* CAcqDriver::getDlgManager()
{
	return s_pDlgManager;
}


CStatic* CAcqDriver::getViewManager()
{
	return s_pViewManager;
}
int CAcqDriver::amPostMessage(UINT uMessage, WPARAM wParam, LPARAM lParam)
{
	if (s_pDlgManager) {
		return s_pDlgManager->PostMessageW(uMessage, wParam, lParam);
	}
	return false;
}
//
//int CAcqDriver::setRecordtype(int nRecordType)
//{
//	if (nRecordType <= ACQRCDTYPE_NONE) return false;
//	if (nRecordType >= ACQRCDTYPE_TOTAL) return false;
//
//	m_nAcqRecordType = nRecordType;
//
//	return true;
//}
//
//
//int CAcqDriver::getRecordType()
//{
//	return m_nAcqRecordType;
//}
//