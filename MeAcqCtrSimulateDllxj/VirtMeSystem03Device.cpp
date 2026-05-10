#include "stdafx.h"
#include "VirtMeSystem03Device.h"


CDriverVirtual03Operate::CDriverVirtual03Operate()
{
}


CDriverVirtual03Operate::~CDriverVirtual03Operate()
{
}


int CDriverVirtual03Operate::_01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData) //CFaceMegSerialPortxj* pFaceComs,
{
	assert(pHdwrCnfg);
	if (!checkInitConfig(true, true, true)) {
		AfxMessageBox(_T("Initializing configuration failed!?"));
		return false;
	}

	(*m_aDeviceConfigAct) = (*m_aDeviceConfigDetect) = (*pHdwrCnfg);
//	m_pFaceMegSerialPort = pFaceComs;
	m_pMegData = pMegData;

	if (!m_pHdwr) {
		m_pHdwr = new CDeviceVirtualxj();
		if (!m_pHdwr) {
			AfxMessageBox(_T("Initialize hardware error!?"));
			return false;
		}
	}
	return true;
	//if (m_pHdwr->checkHardwareGeom() <= 0) {
	//	return false;
	//}

}


int CDriverVirtual03Operate::_02connectCom2Device(CHdwrConfigxj* pHdwrCnfg,  CMeAcqDataxj* pMegData)//CMegSerialPortxj* pCom,
{
	assert(pHdwrCnfg);
	if (!checkInitConfig(true, true, true)) {
		AfxMessageBox(_T("Initializing configuration failed!?"));
		return false;
	}

	(*m_aDeviceConfigAct) = (*m_aDeviceConfigDetect) = (*pHdwrCnfg);
 	//m_pSerialPort = pCom;
	m_pMegData = pMegData;

	if (!m_pHdwr) {
		m_pHdwr = new CDeviceVirtualxj();
		if (!m_pHdwr) {
			AfxMessageBox(_T("Initialize hardware error!?"));
			return false;
		}
	}

	m_pHdwr->m_uDeviceType = pHdwrCnfg->m_nDeviceType;

	return true;


}


int CDriverVirtual03Operate::_02getHdwrParam()
{
	return true;
}


int CDriverVirtual03Operate::_03makeAcgSns() //CHdwrConfigxj* pHdwrCnfg)
{
 
	//check hardware;
	assert(m_pHdwr);
	assert(m_aDeviceConfigAct);
 
	
	if (!m_pHdwr->makeAcgSns(m_aDeviceConfigAct->m_nDeviceType)) {
		AfxMessageBox(_T("Making sensor geometry error!?"));
		return false;
	}
 
	if (m_pHdwr->checkHardwareGeom() < ACQ_CHANL_MIN4SIMULATE) {		//ACQ_CHANL_MIN
 		return false;
	}

 	return true;

	//if ((m_pHdwr->m_uDeviceType != m_aDeviceConfigAct->m_nDeviceType) ||
	//	(m_pHdwr->checkHardwareGeom() <= 0)) {
	//}


}


int CDriverVirtual03Operate::_09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord)
{
	if (pMegData) {
		m_pMegData = pMegData;
	}
	if (!m_pMegData) return false;

	CMEGRecordInfoxj* pRcd = m_pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
	int nTrial = pRcd->m_nTrials;
	__int64 nSample = pRcd->m_nSamples;

	if ((nTrial <= 0) || (nSample <= 0)) {
		return false;
	}

	if (0 >= m_pHdwr->m_chnlGeomAry.Size()) {
		return false;
	}
	if (bRecord) {
		CString sDir = pMegData->m_sDirectory, sName = pMegData->m_sFileName;

		//record trials;
		if (!pMegData->acqInitDataTrlChnlGeom4Record(sDir, sName, nTrial, nSample, &m_pHdwr->m_chnlGeomAry, NULL)) {
			return false;
		}
		m_pMDTrial = m_pMegData->m_pTrialAcq;// getTrialxj(0);
	} else {

		//trial and channel data initialize data should be in the hardware dll
		if (!m_pMegData->acqInitDataTrlChnlGeom4Monit(1, nSample, &m_pHdwr->m_chnlGeomAry, NULL)) {
			return false;
		}
		m_pMDTrial = m_pMegData->m_pTrialAcq;// getTrialxj(0);
	}


	return true;
}

CNeuromoreArray<CAcqChnlGeomxj*>* CDriverVirtual03Operate::getHdwrAcg()
{
	if (!m_pHdwr) return NULL;

	return &m_pHdwr->m_chnlGeomAry;
}

int CDriverVirtual03Operate::manageAcqInitInfo(int nKeep)
{
	CWinApp* pApp = AfxGetApp();
	if (!pApp) {
		AfxMessageBox(_T("Get App error!?"));
		return false;
	}

	CString sSectionStrn = _T("MEGEEG_ACQ_HARDWAR_VIRTUAL");
	CString sEntryIntHdwMod = _T("HARDWARE_MODULE_VIRTUAL");
	CString sEntryStr = _T("ELECTRONIC_MODULE_VIRTUAL");

	if (nKeep) {
		if (m_pHdwr) {
			pApp->WriteProfileInt(sSectionStrn, sEntryIntHdwMod, (int)m_pHdwr->m_uDeviceType);
		}
		//pApp->WriteProfileString(strSection, strStringItem, _T("test"));
		return 2;
	} else {
		if (m_pHdwr) {
			m_pHdwr->m_uDeviceType = (DEVICE_LINK_TYPE)pApp->GetProfileInt(sSectionStrn, sEntryIntHdwMod, HDWR_VIRT_MEG19S2R);	//defualt is HDW_MODE_MEG19S2R;
		}

		//CString strValue;
		//strValue = pApp->GetProfileString(strSection, strStringItem);
		//ASSERT(strValue == _T("test"));

		return 1;
	}

	return false;
}


int CDriverVirtual03Operate::cleanDevice()
{
	if (m_pHdwr) {
		delete m_pHdwr;
		m_pHdwr = NULL;
	}
	return true;
}


int CDriverVirtual03Operate::setupAcg(CWnd* pView, CDialog* pDlgParent)
{
	if (m_pHdwr) {
		return 	m_pHdwr->setup(pView, pDlgParent);
	}
	return false;
}
