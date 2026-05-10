#include "stdafx.h"
#include "QuSpinDevice.h"
//MEG_OPM_NAME_POS_TYPE QZFM_MOPM21[] =
//{
//	{ _T("MLFP1"), 30, 70.84885, -104.70795, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRFP2"), -30, 71.47003, -105.19913, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLF7"), 72.69882, 56.2587, -55.7489, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLF3"), 56.33652, 111.80359, -59.12506, CHNL_TYPE_MEG_SNSR },
//	{ _T("MZF0"), 5.10071, 134.61945, -63.15979, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRF4"), -53.79196, 115.24002, -59.14627, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRF8"), -70.76645, 58.79044, -58.23456, CHNL_TYPE_MEG_SNSR }, //F8
//	{ _T("MLC3"), 73.39218, 117.82791, 7.74994, CHNL_TYPE_MEG_SNSR },
//	{ _T("MZC0"), 7.43439, 151.83792, 14.09561, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRC4"), -69.77783, 120.59814, 11.16196, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLT3"), 85.19843, 44.54773, -2.21771, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRT4"), -83.14825, 44.76944, -2.4704, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLT5"), 86.19843, 44.54773, -2.21771, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRT6"), -84.14825, 44.76944, -2.4704, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLP3"), 58.04962, 90.87418, 70.72357, CHNL_TYPE_MEG_SNSR },
//	{ _T("MZP0"), 3.71292, 111.62399, 80.86029, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRP4"), -52.92053, 91.36627, 72.34375, CHNL_TYPE_EEG_SNSR },
//	{ _T("MLO1"), 26.81717, 36.34674, 96.58279, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRO2"), -26.47095, 38.18619, 96.38092, CHNL_TYPE_MEG_SNSR },
//	{ _T("MGL0"), 90.92224, 0.8736, -33.5347, CHNL_TYPE_MEG_REF },
//	{ _T("MGR0"), -90.92224, 0.8736, -33.5347, CHNL_TYPE_MEG_REF }
//};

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



CQuSpinDevice::CQuSpinDevice()
{
	m_uDeviceType = HDWR_COM_QUSPIN_MAGSNS;
}


CQuSpinDevice::~CQuSpinDevice()
{
}


int CQuSpinDevice::configure(CHdwrConfigxj* pHwConfig)
{
	if (!pHwConfig) return false;

	// set device parameters from configuration
	m_sName = pHwConfig->m_sSectionHdwrModel;// m_sName;
	m_uDeviceID = pHwConfig->m_nDeviceID;// .m_uDeviceID;

	return true;

	//if (pHwConfig->m_bIsValid == false || pHwConfig->m_bIsEnabled == false)
	//	return false;


}
int CQuSpinDevice::makeAcgSns(DEVICE_LINK_TYPE nDeviceType)
{
	//for QuSpin MEG, AcqSnss were made during detect hardware;
	if (m_chnlGeomAry.Size() <= 0) return false;

	return m_chnlGeomAry.Size();
}
int CQuSpinDevice::addAcgSns(int nID, QZFM4DTParamV1* pQzfm)
{
	if (!pQzfm) return false;

	//maximum, support 21 channels?
	if (nID < 0) return false;
	if (nID >= 21) return false;

	//a new Geometry;
	CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
	if (!pChGeom) goto ErrorEnd;
	pChGeom->nGeoType = GEOM_MEG_SNSR;
	pChGeom->geom.pMsns = new CMEGSensorxj();
	if (!pChGeom->geom.pMsns) goto ErrorEnd;
	pChGeom->geom.pMsns->m_nChannelType = CHNL_TYPE_MEG_SNSR;
	pChGeom->geom.pMsns->setAcqSnsParam(MESNS_HDW_MODE_OPM, 0, &HDW_MOPM21[nID], true, true, true, true);
	//pChGeom->geom.pMsns->m_sNameRaw = pChGeom->geom.pMsns->m_sNameShow = QZFM_MOPM21[nID].sName;
	//pChGeom->geom.pMsns->setSnsPos(MESNS_HDW_MODE_OPM, 0, QZFM_MOPM21[nID].dPosX, QZFM_MOPM21[nID].dPosY, QZFM_MOPM21[nID].dPosZ);
	if (pQzfm) {
		pChGeom->pExData = pQzfm;
		pChGeom->nExType = ACQ_DRIVER_QUSPIN;
		pChGeom->nExSize = sizeof(QZFM4DTParamV1);

		pQzfm->pAcqChnl = pChGeom;	//reciprocal references;
	} else {
		pChGeom->pExData = NULL;
	}
	m_chnlGeomAry.Add(pChGeom); 

	CAcqChnlGeomxj* pRaw = new CAcqChnlGeomxj();
	if (pRaw) {
		(*pRaw) = (*pChGeom);
 		QZFM4DTParamV1* pExData = new 	QZFM4DTParamV1();	assert(pChGeom->pExData);
		if (pExData) {
			(*pExData) = (*pQzfm);
			pRaw->pExData = pExData;
			pRaw->nExType = ACQ_DRIVER_QUSPIN;
			pRaw->nExSize = sizeof(QZFM4DTParamV1);
		} else {
			pRaw->pExData = NULL;
		}
 		m_acgRaw.Add(pRaw);
	}

	m_sHdwChnlModuleName = _T("OPM MEG System");

	return true;

ErrorEnd:

	return false;

}

int CQuSpinDevice::acgSns2chnl(CMeAcqDataxj*  pMegData, int nTrial, __int64 nSample, BOOL bRecordTrial)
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





int CQuSpinDevice::cleanSns()
{
	m_chnlGeomAry.Clear();
	m_acgRaw.Clear();

	assert(m_chnlGeomAry.Size() <= 0);

	return true;
}
