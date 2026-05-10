#include "stdafx.h"
#include "FaceMeAcq.h"
//#include "DlgAcqChnlManager.h"

CFaceMeAcq::CFaceMeAcq()
	:m_nAcqDriverType(ACQ_DRIVER_VIRTUAL) 
	, m_pVirtMeSystem(NULL)
	, m_pBciOpenCom(NULL)
	, m_pBciOpenWifi(NULL)
	, m_pQuSpinDriver(NULL)
	, m_pNIcDaqDriver(NULL)
{

}


CFaceMeAcq::~CFaceMeAcq()
{
	cleanHdwr();
}

CNeuromoreArray<CAcqChnlGeomxj*>*  CFaceMeAcq::getHdwrAcg()
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->getHdwrAcg();
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				return m_pBciOpenCom->getHdwrAcg();
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
 			if (m_pBciOpenWifi) {
				return m_pBciOpenWifi->getHdwrAcg();
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				return m_pQuSpinDriver->getHdwrAcg();
			}
			break;
		case ACQ_DRIVER_NBCIBO:
			if (m_pNbciboDriver) {
				//return m_pNbciboDriver->getHdwrAcg();
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				return m_pNIcDaqDriver->getHdwrAcg();
			}
			break;		default:
			break;
	}
	return NULL;
}


int CFaceMeAcq::manageAcqInitInfo(int nKeep)
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				m_pVirtMeSystem->manageAcqInitInfo(nKeep);
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				m_pBciOpenCom->manageAcqInitInfo(nKeep);
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				m_pBciOpenWifi->manageAcqInitInfo(nKeep);
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				m_pQuSpinDriver->manageAcqInitInfo(nKeep);
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				m_pNIcDaqDriver->manageAcqInitInfo(nKeep);
			}
			break;	
		default:
			break;
	}
	return true;
}
 
int CFaceMeAcq::cleanHdwr()
{
	clearDevices();
	if (m_pVirtMeSystem) {
		delete m_pVirtMeSystem;
		m_pVirtMeSystem = NULL;
	}
	if (m_pBciOpenCom) {
		delete m_pBciOpenCom;
		m_pBciOpenCom = NULL;
	}
	if (m_pBciOpenWifi) {
		delete m_pBciOpenWifi;
		m_pBciOpenWifi = NULL;
	}
	if (m_pQuSpinDriver) {
		delete m_pQuSpinDriver;
		m_pQuSpinDriver = NULL;
	}
	if (m_pNIcDaqDriver) {
		delete m_pNIcDaqDriver;
		m_pNIcDaqDriver = NULL;
	}
	m_nAcqDriverType = ACQ_DRIVER_VIRTUAL; //alway runs

	return true;
}


int CFaceMeAcq::clearDevices()
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				m_pVirtMeSystem->cleanDevice();
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				m_pBciOpenCom->cleanDevice();
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				m_pBciOpenWifi->cleanDevice();
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				m_pQuSpinDriver->cleanDevice();
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				m_pNIcDaqDriver->cleanDevice();
			}
			break;
		default:
			break;
	}
	return true;
}


CAcqDriverxj* CFaceMeAcq::getDeviceDriver()
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			return m_pVirtMeSystem;
			break;
		case ACQ_DRIVER_OPENBCICOM:
			return m_pBciOpenCom;
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			return m_pBciOpenWifi;
			break;
		case ACQ_DRIVER_QUSPIN:
			return m_pQuSpinDriver;
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			return m_pNIcDaqDriver;
			break;
		default:
			break;
	}
	return NULL;
}


CHardWareInfoxj* CFaceMeAcq::getHdwrDevice()
{
	switch (m_nAcqDriverType) {
	case ACQ_DRIVER_VIRTUAL:
		if (m_pVirtMeSystem) {
			return m_pVirtMeSystem->m_pHdwr;
		}
		break;
	case ACQ_DRIVER_OPENBCICOM:
		if (m_pBciOpenCom) {
			return m_pBciOpenCom->m_pDeviceBci;
		}
		break;
	case ACQ_DRIVER_OPENBCIWIFI:
		if (m_pBciOpenWifi) {
			return m_pBciOpenWifi->getDevice(false);
		}
		break;
	case ACQ_DRIVER_QUSPIN:
		if (m_pQuSpinDriver) {
			return m_pQuSpinDriver->m_pDeviceQuspin;
		}
		break;
	case ACQ_DRIVER_NI9205cDAQ9171:
		if (m_pNIcDaqDriver) {
			return m_pNIcDaqDriver->getDevice(0);
		}
		break;
	default:
		break;
	}
	return NULL;
}
