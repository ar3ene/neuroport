#include "stdafx.h"
#include "MeDeviceNI9205.h"
#include "..\CommonHardwareMesDll\HardwareDeviceDefinexj.h"
int setCtrMxgSnsParm(CMeAcqTrialxj* pMDTrial) // ESensorDirection direction)
{
	if (!pMDTrial) return false;
	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
	int nTc = pMDTrial->getTotalChannel();
	for (int c = 0; c < nTc; c++) {
		//setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		if (ppC[c]->isEEGChannel()) {
			;// m_aEegChnl.Add(sensor);// add sensors to our lists
		} else if (ppC[c]->isAcceleratChnl()) {
			//sensor->m_dAcqSampleRate = m_dSamplingRate;
			ppC[c]->m_dMinPhysical = -2000.0;// GetChannel()->SetMinValue(-2000.0);
			ppC[c]->m_dMaxPhysical = 1996.1;//GetChannel()->SetMaxValue(1996.1);
			ppC[c]->m_sUnit = "mm/s^2";//GetChannel()->SetUnit("mm/s^2");

		} else {
			//has nothing to set currently
			;
		}
	}

	return true;
}

CMeDeviceNI9205::CMeDeviceNI9205()
{
	m_uDeviceType = HDWR_NI9205cDAQ9171_SINGL2COM32EEG;

}


CMeDeviceNI9205::~CMeDeviceNI9205()
{
}


int CMeDeviceNI9205::configure(CHdwrConfigxj* pHwConfig)
{
	if (!pHwConfig) return false;

	// set device parameters from configuration
	m_uDeviceType = pHwConfig->m_nDeviceType;// .m_uDeviceID;
	m_uDeviceID = pHwConfig->m_nDeviceID;// .m_uDeviceID;
	m_sName = pHwConfig->m_sDeviceTypeName;// m_sName;

	return true;

	//if (pHwConfig->m_bIsValid == false || pHwConfig->m_bIsEnabled == false)
	//	return false;


}
int CMeDeviceNI9205::makeAcgSns(int nDeviceType)
{
	cleanGeom();

	switch (nDeviceType) {
		case   HDWR_NI9205cDAQ9171_SINGL2COM32MEG: //NIAI_SING2COM32BIPOL:
			for (int i = 0; i < 32; i++) {
				CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
				if (!pChGeom) return false;
				pChGeom->nGeoType = GEOM_MEG_SNSR;
				pChGeom->geom.pMsns = new CMEGSensorxj();
				if (!pChGeom->geom.pMsns) return false;
				pChGeom->geom.pMsns->m_nChannelType = CHNL_TYPE_MEG_SNSR;
				pChGeom->geom.pMsns->setAcqSnsParam(MESNS_HDW_MODE_OPM, 0, &HDW_MOPM32[i], true, true, true, true);
				pChGeom->pExData = NULL;
				m_chnlGeomAry.Add(pChGeom);

				CAcqChnlGeomxj* pR = new CAcqChnlGeomxj();
				if (pR) {
					(*pR) = (*pChGeom);
					m_acgRaw.Add(pR);
				}

				m_nChnlCrnt = m_chnlGeomAry.Size() - 1;
				//(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);
			}
			break;
		case HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG://  NIAI_PAIR4DIF16UNIPOL :
			for (int i = 0; i < 16; i++) {
				CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
				if (!pChGeom) return false;
				pChGeom->nGeoType = GEOM_MEG_SNSR;
				pChGeom->geom.pMsns = new CMEGSensorxj();
				if (!pChGeom->geom.pMsns) return false;
				pChGeom->geom.pMsns->m_nChannelType = CHNL_TYPE_MEG_SNSR;
				pChGeom->geom.pMsns->setAcqSnsParam(MESNS_HDW_MODE_OPM, 0, &HDW_MOPM32[i], true, true, true, true);
				//pChGeom->geom.pMsns->m_sNameRaw = pAcg->geom.pMsns->m_sNameShow = sName;

				pChGeom->pExData = NULL;
				m_chnlGeomAry.Add(pChGeom);
 
				CAcqChnlGeomxj* pR = new CAcqChnlGeomxj();
				if (pR) {
					(*pR) = (*pChGeom);
					m_acgRaw.Add(pR);
				}

 				m_nChnlCrnt = m_chnlGeomAry.Size() - 1;
			}
			break;

		case HDWR_NI9205cDAQ9171_SINGL2COM32EEG://  NIAI_SING2COM32BIPOL :
			for (int i = 0; i < 32; i++) {
				addSns(HDW_EEG32[i].sName, GEOM_EEG_ELTD, true);
				m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_nChannelType = HDW_EEG32[i].nChnlType;
				m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->setAcqElcParam(&HDW_EEG32[i]);

				m_chnlGeomAry[m_nChnlCrnt]->pExData = NULL;
				m_chnlGeomAry[m_nChnlCrnt]->nExSize = 0;
				m_chnlGeomAry[m_nChnlCrnt]->nExType = ACQ_DRIVER_NI9205cDAQ9171;

				(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);
			}
			break;
		case  HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG:// NIAI_PAIR4DIF16UNIPOL :
			for (int i = 0; i < 16; i++) {
				addSns(OPENBCI_DAISY[i].sName, GEOM_EEG_ELTD, true);
				m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_nChannelType = OPENBCI_DAISY[i].nChnlType;
				m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->setAcqElcParam(&OPENBCI_DAISY[i]);

				m_chnlGeomAry[m_nChnlCrnt]->pExData = NULL;
				m_chnlGeomAry[m_nChnlCrnt]->nExSize = 0;
				m_chnlGeomAry[m_nChnlCrnt]->nExType = ACQ_DRIVER_NI9205cDAQ9171;

				(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);
			}
			break;
		default:
			ASSERT(false);
	}

	return m_chnlGeomAry.Size();
}
int CMeDeviceNI9205::acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial)
{
	assert(pMegData);

	//1.check  sensors
	if (m_chnlGeomAry.Size() <= 0) {
		AfxMessageBox(_T("Initialize hardware sensors first!?"));
		return false;
	}

	//2. check channel;
	if (!pMegData) return false;
	if (0 < pMegData->getTotalMEGChannel(false, false)) {
		if (IDNO == AfxMessageBox(_T("Exist channels will be deleted?!"), MB_YESNO)) {
			return false;
		}
	}

	CMEGRecordInfoxj* pRcd = pMegData->getMEGRecordInfoxj(); ASSERT(pRcd);
	pRcd->m_dSampleRate = pRcd->m_dBkSamplRate = m_dSamplingRate;
	if (nTrial <= 0) {
		nTrial = pRcd->m_nTrials;
	}
	if (nSample <= 0) {
		nSample = pRcd->m_nSamples;
	}
	if (bRecordTrial) {
		CString sDir = pMegData->m_sDirectory, sName = pMegData->m_sFileName;

		//record trials;
		if (!pMegData->acqInitDataTrlChnlGeom4Record(sDir, sName, nTrial, nSample, &m_chnlGeomAry, setCtrMxgSnsParm)) {
			return false;
		}

		//CMeAcqTrialxj* pMDTrial = pMegData->getTrialRecord(0);
		//if (pMDTrial) {
		//	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
		//	int nTc = pMDTrial->getTotalChannel();
		//	for (int c = 0; c < nTc; c++) {
		//		setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		//	}
		//}
	} else {
		if (!pMegData->acqInitDataTrlChnlGeom4Monit(1, nSample, &m_chnlGeomAry, setCtrMxgSnsParm)) {
			return false;
		}

		//CMeAcqTrialxj* pMDTrial = pMegData->m_pTrialMonit;//  getTrialxj(0);
		//setSensorParam(pMDTrial);

		//if (pMDTrial) {
		//	CMeAcgChannelxj** ppC = pMDTrial->getAllChannelPt();
		//	int nTc = pMDTrial->getTotalChannel();
		//	for (int c = 0; c < nTc; c++) {
		//		setSensorParam(ppC[c]);// AddSensor(ppC[c]);
		//	}
		//}
	}

	return true;

}





int CMeDeviceNI9205::cleanSns()
{
	m_chnlGeomAry.Clear();
	m_acgRaw.Clear();

	assert(m_chnlGeomAry.Size() <= 0);

	return true;
}
