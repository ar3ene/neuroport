#include "stdafx.h"
#include "FaceMeAcqxj.h"


CFaceMeAcqxj::CFaceMeAcqxj()
{
}


CFaceMeAcqxj::~CFaceMeAcqxj()
{
}


int CFaceMeAcqxj::setCombSamplingRate(CComboBox& cmbSr)
{
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if (!m_pVirtMeSystem) {
				m_pVirtMeSystem = new CDriverVirtualxj();
				if (!m_pVirtMeSystem) return false;
			}
			m_pVirtMeSystem->setCombSamplingRate(cmbSr);
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (!m_pBciOpenCom) {
				m_pBciOpenCom = new CExgDriverBciOpenxj();
				if (!m_pBciOpenCom) return false;
			}
			m_pBciOpenCom->setCombSamplingRate(cmbSr);
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (!m_pBciOpenWifi) {
				m_pBciOpenWifi = new CFaceBoardShimxj();
				if (!m_pBciOpenWifi) return false;
			}
			m_pBciOpenWifi->setCombSamplingRate(cmbSr);
			break;
		case ACQ_DRIVER_QUSPIN:
			if (!m_pQuSpinDriver) {
				m_pQuSpinDriver = new CQuSpinDriverxj();
				if (!m_pQuSpinDriver) return false;
			}
			m_pQuSpinDriver->setCombSamplingRate(cmbSr);
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (!m_pNIcDaqDriver) {
				m_pNIcDaqDriver = new CMeNicDaq9171Driverxj();
				if (!m_pNIcDaqDriver) return false;
			}
			m_pNIcDaqDriver->setCombSamplingRate(cmbSr);
			break;
		default:
			break;
	}
 
	return true;
}


double CFaceMeAcqxj::getSmpRate4scale(int& nScale, CComboBox* pCmb)
{
	
	switch (m_nAcqDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			ASSERT(m_pVirtMeSystem);
			return m_pVirtMeSystem->getSmpRate4scale(nScale,pCmb);
			break;
		case ACQ_DRIVER_OPENBCICOM:
			assert(m_pBciOpenCom);
			return m_pBciOpenCom->m_dSampleRate;
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			assert(m_pBciOpenWifi);
			return m_pBciOpenWifi->m_dSampleRate;
			break;
		case ACQ_DRIVER_QUSPIN:
			assert(m_pQuSpinDriver);
			return m_pQuSpinDriver->m_dSampleRate;
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			m_pNIcDaqDriver->m_dSampleRate;
			break;
		default:
			break;
	}

	return 1.0;
	//if (!m_pVirtMeSystem) {
	//	m_pVirtMeSystem = new CDriverVirtualxj();
	//	if (!m_pVirtMeSystem) return false;
	//}
}


int CFaceMeAcqxj::setupDevices(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData)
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
			return m_pVirtMeSystem->setupSimulSgnl(NULL);
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if (!m_pBciOpenCom) {
				m_pBciOpenCom = new CExgDriverBciOpenxj();
				if (!m_pBciOpenCom) return false;
			}
			return m_pBciOpenCom->showDlgOpenBciSetting(pHdwrCnfg,pFaceComs, pMegData);
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if (!m_pBciOpenWifi) {
				m_pBciOpenWifi = new CFaceBoardShimxj();
				if (!m_pBciOpenWifi) return false;
			}
			return m_pBciOpenWifi->showDlgOpenBciSetting(pHdwrCnfg,  pMegData);
			break;	
		case ACQ_DRIVER_QUSPIN:
			if (!m_pQuSpinDriver) {
				m_pQuSpinDriver = new CQuSpinDriverxj();
				if (!m_pQuSpinDriver) return false;
			}
			return m_pQuSpinDriver->showDlgQuspinSetting(pHdwrCnfg, pFaceComs, pMegData);
			break;
		case ACQ_DRIVER_NI9205cDAQ9171:
			if (!m_pNIcDaqDriver) {
				m_pNIcDaqDriver = new CMeNicDaq9171Driverxj();
				if (!m_pNIcDaqDriver) return false;
			}
			return m_pNIcDaqDriver->showDlgNiDaqSetting(pHdwrCnfg, pMegData);
			break;
		default:
			break;
	}

	return false;

}
