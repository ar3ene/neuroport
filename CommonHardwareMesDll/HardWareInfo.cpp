#include "stdafx.h"
#include "HardWareInfo.h"

CString CHardWareInfo::m_sPath2HardwareInf = _T(""); // "C\\MeHardware\" ;

CHardWareInfo::CHardWareInfo()
	: m_uDeviceType(HDWR_VIRT_MEG19S2R)
	, m_sHdwChnlModuleName(_T(""))
	, m_pStimTrig(NULL)
	, m_dSamplingRate(300)
	, m_bDriverEnable(0)
 	, m_nBatteryCritical(0)
	, m_nClassLevel(0x01)
	, m_nModality4Usage(MODALITY4USAGE_NONE)
{
	m_nChnlCrnt = -1;
	m_uDeviceID = CORE_INVALIDINDEX32;
	m_sName = "";
	m_nState = HWSTATE_DISCONNECTED;
	m_pLockOwner = NULL;
	m_tInactivityDuration = 0;

	m_nPowerSupplyType = POWERSUPPLY_UNKNOWN;
	m_dBatteryChargeLevel = 0.0;
	m_nReceivedBatteryChargeLevel = false;

	m_dWirelessSignalQuality = 0.0;
	m_nReceivedWirelessSignalQuality = false;
	m_pDriver = NULL;

	m_pDriver = NULL;


}


CHardWareInfo::~CHardWareInfo()
{
	cleanGeom();
}


int CHardWareInfo::cleanGeom()
{
	m_chnlGeomAry.Clear(true);
	m_chnlGeomAry.Free();

	m_acgRaw.Clear(true);
	m_acgRaw.Free();

	m_nChnlCrnt = -1;
	return true;

	//int nChnlTotal = m_pChnlGeom.GetSize();
	//for (int i = 0; i < nChnlTotal; i++) {
	//	CAcqChnlGeomxj*	 pGeom = (CAcqChnlGeomxj*)m_pChnlGeom.GetAt(i);
	//	if (pGeom) {
	//		pGeom->clean();
	//		delete pGeom;
	//		pGeom = NULL;
	//	}
 //	}
	//m_pChnlGeom.RemoveAll();
	//m_nChnlCrnt = -1;

}


int CHardWareInfo::makeAcgSns(DEVICE_LINK_TYPE nDeviceType)
{
	cleanGeom();
	if (-1 == nDeviceType) {
		nDeviceType = m_uDeviceType;

	}
	if ((ACQ_DRIVER_INVALIDE >= nDeviceType)  || 
		(ACQ_DRIVER_NOT_IMPLEMENT <= nDeviceType)){
		return false;
	}

	return true;
//	switch (nDeviceType) {
//		case HDWR_VIRT_MEG19S2R:
//			{
//				int nChnlTotal = 21;
//				m_nChnlCrnt = 0;
//				for (int c = 0; c < nChnlTotal; c++) {
//					CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
//					if (!pChGeom) goto ErrorEnd;
//					pChGeom->nGeoType = GEOM_MEG_SNSR;
//					pChGeom->geom.pMsns = new CMEGSensorxj();
//					if (!pChGeom->geom.pMsns) goto ErrorEnd;
//					pChGeom->geom.pMsns->m_sNameRaw = pChGeom->geom.pMsns->m_sNameShow = HDW_MOPM21[c].sName;
//					pChGeom->geom.pMsns->m_nChannelType = HDW_MOPM21[c].nChnlType;
//					pChGeom->geom.pMsns->setSnsPos(MESNS_HDW_MODE_OPM, 0, HDW_MOPM21[c].dPosX, HDW_MOPM21[c].dPosY, HDW_MOPM21[c].dPosZ);
//					m_chnlGeomAry.Add(pChGeom);//	m_pChnlGeom.Add(pChGeom);
//				}
//			}
//			break;
//		case HDWR_VIRT_EEG19C2R:
//			{
//				int nChnlTotal = 21;
//				m_nChnlCrnt = 0;
//				for (int c = 0; c < nChnlTotal; c++) {
//					CAcqChnlGeomxj* pChGeom  = new CAcqChnlGeomxj();
//					if (!pChGeom) goto ErrorEnd;
//					pChGeom->nGeoType = GEOM_EEG_ELTD;
//					pChGeom->geom.pEetd = new CEEGelectrodexj();
//					if (!pChGeom->geom.pEetd) goto ErrorEnd;
//					pChGeom->geom.pEetd->m_sGivenName = pChGeom->geom.pEetd->m_sHardwareName = HDW_MOPM21[c].sName;
//					pChGeom->geom.pEetd->m_nElectrodeType = HDW_MOPM21[c].nChnlType;
//					pChGeom->geom.pEetd->m_dOrn4[0] = HDW_MOPM21[c].dPosX;
//					pChGeom->geom.pEetd->m_dOrn4[1] = HDW_MOPM21[c].dPosY;
//					pChGeom->geom.pEetd->m_dOrn4[2] = HDW_MOPM21[c].dPosZ;
//					m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);
//				}
//			}
//			break;
//		default:
//			if (IDYES == AfxMessageBox(_T("Hardware mode is not supported,use default module?"), MB_YESNO)) {
//				int nChnlTotal = 8;
//				m_nChnlCrnt = 0;
//				for (int c = 0; c < nChnlTotal; c++) {
//					CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
//					if (!pChGeom) goto ErrorEnd;
//					pChGeom->nGeoType = GEOM_MEG_SNSR;
//					pChGeom->geom.pMsns = new CMEGSensorxj();
//					if (!pChGeom->geom.pMsns) goto ErrorEnd;
//					pChGeom->geom.pMsns->m_sNameRaw = pChGeom->geom.pMsns->m_sNameRaw = HDW_MOPM21[c].sName;
//					pChGeom->geom.pMsns->m_nChannelType = HDW_MOPM21[c].nChnlType;
//					pChGeom->geom.pMsns->setSnsPos(MESNS_HDW_MODE_OPM, 0, HDW_MOPM21[c].dPosX, HDW_MOPM21[c].dPosY, HDW_MOPM21[c].dPosZ);
//					m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);
//				}
//			} else {
//				return false;
//			}
//	}
//	//
//
//	//EKG and EOG;
//	for (int c = 0; c < 4; c++) {
//		CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
//		if (!pChGeom) goto ErrorEnd;
//		pChGeom->nGeoType = GEOM_EEG_ELTD;
//		pChGeom->geom.pEetd = new CEEGelectrodexj();
//		if (!pChGeom->geom.pEetd) goto ErrorEnd;
//		if (c < 2) {
//			pChGeom->geom.pEetd->m_sGivenName = _T("EKG");
//			pChGeom->geom.pEetd->m_nElectrodeType = CHNL_TYPE_EKG_CH;
//		} else {
//			pChGeom->geom.pEetd->m_sGivenName = _T("EOG");
//			pChGeom->geom.pEetd->m_nElectrodeType = CHNL_TYPE_EOG_CH;
// 		}
//		m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);
//	}
//
//	//Stimulus;
//	CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
//	if (!pChGeom) goto ErrorEnd;
//	pChGeom->nGeoType = GEOM_STIM_TRIG;
//	pChGeom->geom.pStimTrig = new CStimTrigxj();
//	if (!pChGeom->geom.pStimTrig) goto ErrorEnd;
//	pChGeom->geom.pStimTrig->m_sName = _T("Stim");
//	pChGeom->geom.pStimTrig->m_nStimChnlType = CHNL_TYPE_STIM_DIGITAL;
//	m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);
//
//	m_pStimTrig = pChGeom->geom.pStimTrig; //easy to control?
//
//
//	m_uDeviceType = nDeviceType;
//
//	return true;
//
//ErrorEnd:
//
//	return false;
}


int CHardWareInfo::checkHardwareGeom()
{
	int nFindHdwSns = 0;
	switch (m_uDeviceType) {
		case HDWR_VIRT_MEG19S2R:
			{
				int  nChnlTotal = m_chnlGeomAry.Size();//m_pChnlGeom.GetSize();
 				for (int c = 0; c < nChnlTotal; c++) {
					CAcqChnlGeomxj* pChnlGoem = m_chnlGeomAry[c];// (CAcqChnlGeomxj*)m_pChnlGeom.GetAt(c);
					if (!pChnlGoem) continue;
					if (!pChnlGoem->geom.pMsns) continue;
					nFindHdwSns++;
 				}
			}
			break;
		case HDWR_VIRT_EEG19C2R:
			{
				int  nChnlTotal = m_chnlGeomAry.Size();//m_pChnlGeom.GetSize();
				for (int c = 0; c < nChnlTotal; c++) {
					CAcqChnlGeomxj* pChnlGoem = m_chnlGeomAry[c];//(CAcqChnlGeomxj*)m_pChnlGeom.GetAt(c);
					if (!pChnlGoem) continue;
					if (!pChnlGoem->geom.pEetd) continue;
					nFindHdwSns++;
				}
			}
			break;
		default:
			//AfxMessageBox(_T("Hardware mode is not supported, please load cutomized file"));
			{
				int  nChnlTotal = m_chnlGeomAry.Size();//m_pChnlGeom.GetSize();
				for (int c = 0; c < nChnlTotal; c++) {
					CAcqChnlGeomxj* pChnlGoem = m_chnlGeomAry[c];//(CAcqChnlGeomxj*)m_pChnlGeom.GetAt(c);
					if (!pChnlGoem) continue;
 					nFindHdwSns++;
				}
			}
			//return 0;

	}

	return nFindHdwSns;
}


CAcqChnlGeomxj* CHardWareInfo::getSelectChnlGeom(int nListID)
{
	int  nChnlTotal = m_chnlGeomAry.Size();//m_pChnlGeom.GetSize();
	for (int c = 0; c < nChnlTotal; c++) {
		CAcqChnlGeomxj* pChnlGoem = m_chnlGeomAry[c];//(CAcqChnlGeomxj*)m_pChnlGeom.GetAt(c);
		if (!pChnlGoem) continue;
		if (nListID == pChnlGoem->nListID) {
			m_nChnlCrnt = c;
			return pChnlGoem;
		}

	}
	return NULL;
}


CAcqChnlGeomxj* CHardWareInfo::getChnlGeom(int nId)
{
	if (-1 == nId) {
		nId = m_nChnlCrnt;
	}
	int  nChnlTotal = m_chnlGeomAry.Size();//m_pChnlGeom.GetSize(); 
	if (nChnlTotal <= 0) return NULL;
	if (nId < 0) nId = 0;
	if (nId > nChnlTotal) nId = nChnlTotal - 1;


	//CAcqChnlGeomxj* pChnlGoem = (CAcqChnlGeomxj*)m_pChnlGeom.GetAt(nId);
	return m_chnlGeomAry[nId];// pChnlGoem;
}


int CHardWareInfo::deleteChnlGeom(int nId)
{
	if (-1 == nId) {
		nId = m_nChnlCrnt;
	}
	int  nChnlTotal = m_chnlGeomAry.Size();//m_pChnlGeom.GetSize();
	if (nChnlTotal <= 0) return NULL;
	if (nId < 0) nId = 0;
	if (nId > nChnlTotal) nId = nChnlTotal - 1;


	m_chnlGeomAry.Remove(nId);// m_pChnlGeom.RemoveAt(nId);

	return (nChnlTotal-1);
}


CAcqChnlGeomxj*  CHardWareInfo::addSns(CString sName, int nType, int nRaw)
{
	CAcqChnlGeomxj* pAcg = new CAcqChnlGeomxj();  if (!pAcg) return NULL;
	switch (nType) {
		case GEOM_MEG_SNSR:
			pAcg->geom.pMsns = new CMEGSensorxj();
			if (!pAcg->geom.pMsns) {
				delete pAcg; return NULL;
			}
			pAcg->geom.pMsns->m_sNameRaw = pAcg->geom.pMsns->m_sNameShow = sName;
			break;
		case GEOM_EEG_ELTD:
			pAcg->geom.pEetd = new CEEGelectrodexj();
			if (!pAcg->geom.pEetd) {
				delete pAcg; return NULL;
			}
			pAcg->geom.pEetd->m_sHardwareName = pAcg->geom.pEetd->m_sGivenName = sName;
			break;
		case GEOM_STIM_TRIG:
			pAcg->geom.pStimTrig = new CStimTrigxj();
			if (!pAcg->geom.pStimTrig) {
				delete pAcg; return NULL;
			}
			pAcg->geom.pStimTrig->m_sInfo = pAcg->geom.pStimTrig->m_sName = sName;
			break;
		case   GEOM_MSC_INFO:
			pAcg->geom.pMisc = new CMisceSnsrxj();
			if (!pAcg->geom.pMisc) {
				delete pAcg; return NULL;
			}
			pAcg->geom.pMisc->m_sName = pAcg->geom.pMisc->m_sNameRaw = sName;
			break;
		case   GEOM_SNS_ACC:
			pAcg->geom.pAcc = new CSensorAcceleratorxj();
			if (!pAcg->geom.pAcc) {
				delete pAcg; return NULL;
			}
			pAcg->geom.pAcc->m_sName = pAcg->geom.pAcc->m_sInfo = sName;
			break;
		default:
			;
	}
	pAcg->nGeoType = nType;

	m_chnlGeomAry.Add(pAcg);
	if (nRaw) {
		CAcqChnlGeomxj* pR = new CAcqChnlGeomxj();
		if (pR) {
			(*pR) = (*pAcg);
		}
		m_acgRaw.Add(pR);
	}

	m_nChnlCrnt = m_chnlGeomAry.Size()-1;

	return pAcg;
}
