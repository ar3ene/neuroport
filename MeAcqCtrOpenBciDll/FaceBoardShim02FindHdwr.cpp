#include "stdafx.h"
#include "FaceBoardShim02FindHdwr.h"


CFaceBoardShim02FindHdwr::CFaceBoardShim02FindHdwr()
{
}


CFaceBoardShim02FindHdwr::~CFaceBoardShim02FindHdwr()
{
}
 
int CFaceBoardShim02FindHdwr::detectDevices()
{
	//if (m_pExgDriver) {
	//	//m_pExgDriver->DetectDevices();
	//	if (m_pExgDriver->m_pDeviceBci) {
	//		m_nBoardID = m_pExgDriver->m_pDeviceBci->m_uDeviceType;
	//	}
	//}

	if (!checkInitConfig(true, true, true)) return false;
	m_bSearchDevice = true;

	m_aDeviceConfigDetect->m_bIsValid = false;
	m_aDeviceConfigDetect->m_bIsEnabled = false;
	m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FINDING;

	CMeBoardxjWifiOBxj* pBd = getDevice(true);
	if (!pBd) {
		m_bSearchDevice = false;
		return false;
	}
	
	pBd->find_wifi_shield();
	if (!pBd->m_bFindWifiShield) {
		m_bSearchDevice = false;
		return false;
	}

	// check for Create Device
	m_aDeviceConfigDetect->m_bIsValid = true;
	m_aDeviceConfigDetect->m_bIsEnabled = true;
	assert((m_aDeviceConfigDetect->m_bIsValid) && (m_aDeviceConfigDetect->m_bIsEnabled));
	//assert((m_aDeviceConfigAct->m_bIsValid) && (m_aDeviceConfigAct->m_bIsEnabled));

	// create new open bci headset
	//cleanDevice();
	//m_pDeviceBci = static_cast<CExgDeviceBci*>(CreateDevice(m_aDeviceConfigAct->m_nDeviceType));//mDriver->
	//assert(m_pDeviceBci);
	pBd->m_bDriverEnable = true;
	// configure device
	//pBd->Configure(m_aDeviceConfigAct);

	registDeviceBoardInfoInfo(true);
	m_nAcqStage = OPENBCI_ACQ_STAGE_HDWR_FOUND;
	m_bSearchDevice = false;

	return true;

/*

	switch (m_nBoardID) {
		case  HDWR_WIFI_OPENBCI_DAISY:
			if (m_pWifiCytonDaisy) {
				 m_pWifiCytonDaisy->find_wifi_shield();
  			}
			break;
		case  HDWR_WIFI_OPENBCI_CYTON:
			if (m_pWifiCyton) {
				m_pWifiCyton->find_wifi_shield();
 			}
			break;		
		default:
			break;
	}
	return 0;*/
}
 
int CFaceBoardShim02FindHdwr::link_wifi_shield(const char *ip_addr, int nPort)
{
	CMeBoardxjWifiOBxj* pBd = getDevice(false);
	if (!pBd) {
		return false;
	}

	pBd->find_wifi_shield();
	if (!pBd->link_wifi_shield(ip_addr, nPort)) {
		return false;
	}
	return true;

	//switch (m_nBoardID) {
	//	case  HDWR_WIFI_OPENBCI_DAISY:
	//		if (m_pWifiCytonDaisy) {
	//			m_pWifiCytonDaisy->link_wifi_shield(ip_addr, nPort);
	//		 
	//		}
	//		break;
	//	default:
	//		break;
	//}

}
//
//
//int CFaceBoardShim02FindHdwr::findWifiShield()
//{
//
//	CMeBoardxjWifiOBxj* pBd = getDevice(true);
//	if (!pBd) {
//		m_bSearchDevice = false;
//		return false;
//	}
//
//	pBd->find_wifi_shield();
//	if (!pBd->m_bFindWifiShield) {
//		m_bSearchDevice = false;
//		return false;
//	}
//
//	return true;
//	//if (!m_pWifiUtility) {
//	//	m_pWifiUtility = new CWifiUtilityxj();
//	//	if (!m_pWifiUtility) return false;
//	//}
//	//m_pWifiUtility->enumerateWlan();
//	////m_pWifiUtility->checkWifi2();
//	//CString test;
//	////m_pWifiUtility->getWifiProfile(test);
//	//m_pWifiUtility->winsock2();
//	//m_pWifiUtility->socktest4();
//
//}
