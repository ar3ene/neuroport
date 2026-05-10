#include "stdafx.h"
#include "FaceMeAcq01InitCheck.h"


CFaceMeAcq01InitCheck::CFaceMeAcq01InitCheck()
{
}


CFaceMeAcq01InitCheck::~CFaceMeAcq01InitCheck()
{

}


int CFaceMeAcq01InitCheck::_00checkInitHdwr(CHdwrConfigxj* pHdwrCnfg)
{
	if (pHdwrCnfg) {
		if ((ACQ_DRIVER_INVALIDE < pHdwrCnfg->m_nDriverType)
			&& (ACQ_DRIVER_NOT_IMPLEMENT > pHdwrCnfg->m_nDriverType)) {
			m_nAcqDriverType = pHdwrCnfg->m_nDriverType;
		}
	}
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (!m_pVirtMeSystem) {
				m_pVirtMeSystem = new CDriverVirtualxj();
				if (!m_pVirtMeSystem) return false;
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (!m_pBciOpenCom) {
				m_pBciOpenCom = new CExgDriverBciOpenxj();
				if (!m_pBciOpenCom) return false;
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:

			if (!m_pBciOpenWifi) {
				m_pBciOpenWifi = new CFaceBoardShimxj();
				if (!m_pBciOpenWifi) return false;
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if (!m_pQuSpinDriver) {
				m_pQuSpinDriver = new CQuSpinDriverxj();
				if (!m_pQuSpinDriver) return false;
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (!m_pNIcDaqDriver) {
				m_pNIcDaqDriver = new CMeNicDaq9171Driverxj();
				if (!m_pNIcDaqDriver) return false;
			}
			break;
		default:
			break;
	}
	return true;
			//if (!m_pBciOpenCom) {  //need com to setup OpenBci and use WIFI to stream data
			//	m_pBciOpenCom = new CExgDriverBciOpenxj();
			//}
}


int CFaceMeAcq01InitCheck::_01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData)
{
	if (!this->_00checkInitHdwr(pHdwrCnfg)) return false;

	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->_01findConnectHdwr(pHdwrCnfg,  pMegData);
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				return m_pBciOpenCom->_01findConnectHdwr(pHdwrCnfg, pFaceComs, pMegData);
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				return m_pBciOpenWifi->_01findConnectHdwr(pHdwrCnfg,pFaceComs,  pMegData, m_pBciOpenCom);
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				return m_pQuSpinDriver->_01findConnectHdwr(pHdwrCnfg, pFaceComs, pMegData);
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				return m_pNIcDaqDriver->_01findConnectHdwr(pHdwrCnfg, pMegData);
			//	if (!m_pNIcDaqDriver) return false;
			}
			break;
		default:
			break;
	}
	return true;
}

int CFaceMeAcq01InitCheck::_02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData)
{
	if (!this->_00checkInitHdwr(pHdwrCnfg)) return false;

	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->_02connectCom2Device(pHdwrCnfg, pMegData);
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				return m_pBciOpenCom->_02connectCom2Device(pHdwrCnfg, pCom, pMegData);
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				return m_pBciOpenWifi->_02prepare2connectWifishield(pHdwrCnfg, pCom, pMegData, m_pBciOpenCom);
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				return m_pQuSpinDriver->_02connectCom2Device(pHdwrCnfg, pCom, pMegData);
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				return m_pNIcDaqDriver->_02connectCom2Device(pHdwrCnfg, pMegData);
				//if (!m_pNIcDaqDriver) return false;
			}
			break;
		default:
			break;
	}
	return false;
}


int CFaceMeAcq01InitCheck::_03makeAcqSns() //CHdwrConfigxj* pHdwrCnfg
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->_03makeAcgSns();//pHdwrCnfg
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				return m_pBciOpenCom->_03makeAcgSns();//pHdwrCnfg
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				return m_pBciOpenWifi->_03makeAcgSns();//pHdwrCnfg
			}
			break;	
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				return m_pQuSpinDriver->_03makeAcgSns();//pHdwrCnfg
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				return m_pNIcDaqDriver->_03makeAcgSns();
				//if (!m_pNIcDaqDriver) return false;
			}
			break;
		default:
			break;
	}
	return false;
}


int CFaceMeAcq01InitCheck::_09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord)
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (m_pVirtMeSystem) {
				return m_pVirtMeSystem->_09CheckInitTrlChn(pMegData, bRecord);
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (m_pBciOpenCom) {
				return m_pBciOpenCom->_09CheckInitTrlChn(pMegData, bRecord);
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (m_pBciOpenWifi) {
				return m_pBciOpenWifi->_09CheckInitTrlChn(pMegData, bRecord);
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if (m_pQuSpinDriver) {
				return m_pQuSpinDriver->_09CheckInitTrlChn(pMegData, bRecord);
			}
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (m_pNIcDaqDriver) {
				return m_pNIcDaqDriver->_09CheckInitTrlChn(pMegData, bRecord);
				//if (!m_pNIcDaqDriver) return false;
			}
			break;
		default:
			break;
	}
	return false;

}
