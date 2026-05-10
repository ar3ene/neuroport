#include "stdafx.h"
#include "DeviceVirtual.h"


//static ELCTD_POS_NAME_PXYZ HDW_EEG21[] =
//{
//	{ _T("FP1"), 30, 70.84885, -104.70795, CHNL_TYPE_EEG_SNSR },
//	{ _T("FP2"), -30, 71.47003, -105.19913, CHNL_TYPE_EEG_SNSR },
//	{ _T("F7"), 72.69882, 56.2587, -55.7489, CHNL_TYPE_EEG_SNSR },
//	{ _T("F3"), 56.33652, 111.80359, -59.12506, CHNL_TYPE_EEG_SNSR },
//	{ _T("FZ"), 5.10071, 134.61945, -63.15979, CHNL_TYPE_EEG_SNSR },
//	{ _T("F4"), -53.79196, 115.24002, -59.14627, CHNL_TYPE_EEG_SNSR },
//	{ _T("F8"), -70.76645, 58.79044, -58.23456, CHNL_TYPE_EEG_SNSR },
//	{ _T("C3"), 73.39218, 117.82791, 7.74994, CHNL_TYPE_EEG_SNSR },
//	{ _T("CZ"), 7.43439, 151.83792, 14.09561, CHNL_TYPE_EEG_SNSR },
//	{ _T("C4"), -69.77783, 120.59814, 11.16196, CHNL_TYPE_EEG_SNSR },
//	{ _T("T3"), 85.19843, 44.54773, -2.21771, CHNL_TYPE_EEG_SNSR },
//	{ _T("T4"), -83.14825, 44.76944, -2.4704, CHNL_TYPE_EEG_SNSR },
//	{ _T("T5"), 86.19843, 44.54773, -2.21771, CHNL_TYPE_EEG_SNSR },
//	{ _T("T6"), -84.14825, 44.76944, -2.4704, CHNL_TYPE_EEG_SNSR },
//	{ _T("P3"), 58.04962, 90.87418, 70.72357, CHNL_TYPE_EEG_SNSR },
//	{ _T("PZ"), 3.71292, 111.62399, 80.86029, CHNL_TYPE_EEG_SNSR },
//	{ _T("P4"), -52.92053, 91.36627, 72.34375, CHNL_TYPE_EEG_SNSR },
//	{ _T("O1"), 26.81717, 36.34674, 96.58279, CHNL_TYPE_EEG_SNSR },
//	{ _T("O2"), -26.47095, 38.18619, 96.38092, CHNL_TYPE_EEG_SNSR },
//	{ _T("A1"), 90.92224, 0.8736, -33.5347, CHNL_TYPE_EEG_GRND },
//	{ _T("A2"), -90.92224, 0.8736, -33.5347, CHNL_TYPE_EEG_GRND },
//};
//
//static MEG_OPM_NAME_POS_TYPE HDW_MOPM21[] =
//{
//	{ _T("MLFP1"), 30, 70.84885, -104.70795, 0.301, -0.068, -0.948, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRFP2"), -30, 71.47003, -105.19913, -0.7185896, -0.135465, -0.682112, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLF7"), 72.69882, 56.2587, -55.7489, -0.558353, 0.046910094084617, 0.828276138304767, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLF3"), 56.33652, 111.80359, -59.12506, 0.49352212301636, -0.063363, -0.867422, CHNL_TYPE_MEG_SNSR },
//	{ _T("MZF0"), 5.10071, 134.61945, -63.15979, 0.0870658425303876, 0.560139486405403, -0.82381022986727, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRF4"), -53.79196, 115.24002, -59.14627, 0.686138327618361, -0.393667598329074, 0.61175159779023, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRF8"), -70.76645, 58.79044, -58.23456, -0.88980, 0.179021257695174, -0.419761608865798, CHNL_TYPE_MEG_SNSR }, //F8
//	{ _T("MLC3"), 73.39218, 117.82791, 7.74994, 0.835628484552876, 0.480029873217394, -0.26701377609172, CHNL_TYPE_MEG_SNSR },
//	{ _T("MZC0"), 7.43439, 151.83792, 14.09561, -0.0146875730851347, 0.915750282274253, -0.401479, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRC4"), -69.77783, 120.59814, 11.16196, -0.771968, 0.631155627990509, -0.075548, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLT3"), 85.19843, 44.54773, -2.21771, -0.727165, -0.267886, -0.63203, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRT4"), -83.14825, 44.76944, -2.4704, 0.923205, -0.06497, -0.378774, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLT5"), 86.19843, 44.54773, -2.21771, 0.979413, 0.12160, 0.161120, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRT6"), -84.14825, 44.76944, -2.4704, 0.99291, -0.01193, -0.118267, CHNL_TYPE_MEG_SNSR },
//	{ _T("MLP3"), 58.04962, 90.87418, 70.72357, 0.610764, 0.73475, 0.29514, CHNL_TYPE_MEG_SNSR },
//	{ _T("MZP0"), 3.71292, 111.62399, 80.86029, -0.15904, 0.6623, 0.7321, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRP4"), -52.92053, 91.36627, 72.34375, -0.77855, 0.328219, 0.534907, CHNL_TYPE_EEG_SNSR },
//	{ _T("MLO1"), 26.81717, 36.34674, 96.58279, 0.043583, 0.2174, 0.97509, CHNL_TYPE_MEG_SNSR },
//	{ _T("MRO2"), -26.47095, 38.18619, 96.38092, -0.43961, 0.23958, 0.86564, CHNL_TYPE_MEG_SNSR },
//	{ _T("MGL0"), 90.92224, 0.8736, -33.5347, 1.0, 0.0, 0.0, CHNL_TYPE_MEG_REF },
//	{ _T("MGR0"), -90.92224, 0.8736, -33.5347, -1.0, 0.0, 0.0, CHNL_TYPE_MEG_REF }
//};



CDeviceVirtual::CDeviceVirtual()
{
}


CDeviceVirtual::~CDeviceVirtual()
{
}

int CDeviceVirtual::makeAcgSns(DEVICE_LINK_TYPE nDeviceType)
{
	cleanGeom();
	if (HDWR_MODE_INVALIDE == nDeviceType) {
		nDeviceType = m_uDeviceType;
	}

	switch (nDeviceType) {
		case HDWR_VIRT_MEG19S2R:
			{
				int nChnlTotal = 21;
				m_nChnlCrnt = 0;
				for (int c = 0; c < nChnlTotal; c++) {
					CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
					if (!pChGeom) goto ErrorEnd;
					pChGeom->nGeoType = GEOM_MEG_SNSR;
					pChGeom->geom.pMsns = new CMEGSensorxj();
					if (!pChGeom->geom.pMsns) goto ErrorEnd;
					//pChGeom->geom.pMsns->m_sNameRaw = pChGeom->geom.pMsns->m_sNameShow = HDW_MOPM21[c].sName;
					pChGeom->geom.pMsns->m_nChannelType = CHNL_TYPE_MEG_SNSR;
					//pChGeom->geom.pMsns->setSnsPos(MESNS_HDW_MODE_OPM, 0, HDW_MOPM21[c].dPosX, HDW_MOPM21[c].dPosY, HDW_MOPM21[c].dPosZ);
					pChGeom->geom.pMsns->setAcqSnsParam(MESNS_HDW_MODE_OPM, 0, &HDW_MOPM21[c], true,true,true,true);
					m_chnlGeomAry.Add(pChGeom);//	m_pChnlGeom.Add(pChGeom);

					CAcqChnlGeomxj* pRaw = new CAcqChnlGeomxj();
					if (pRaw) {
						(*pRaw) = (*pChGeom);
						m_acgRaw.Add(pRaw);
					}
				}
				m_sHdwChnlModuleName = _T("AM21C MEG System");
			}
			break;
		case HDWR_VIRT_EEG19C2R:
			{
				int nChnlTotal = 21;
				m_nChnlCrnt = 0;
				for (int c = 0; c < nChnlTotal; c++) {
					CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
					if (!pChGeom) goto ErrorEnd;
					pChGeom->nGeoType = GEOM_EEG_ELTD;
					pChGeom->geom.pEetd = new CEEGelectrodexj();
					if (!pChGeom->geom.pEetd) goto ErrorEnd;
					pChGeom->geom.pEetd->m_nChannelType = CHNL_TYPE_EEG_SNSR;
					pChGeom->geom.pEetd->setAcqElcParam(&HDW_EEG21[c]);
					//pChGeom->geom.pEetd->m_sGivenName = pChGeom->geom.pEetd->m_sHardwareName = HDW_EEG21[c].sName;
					//pChGeom->geom.pEetd->m_dPos4[0] = HDW_EEG21[c].dPosX;
					//pChGeom->geom.pEetd->m_dPos4[1] = HDW_EEG21[c].dPosY;
					//pChGeom->geom.pEetd->m_dPos4[2] = HDW_EEG21[c].dPosZ;
					m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);

					CAcqChnlGeomxj* pRaw = new CAcqChnlGeomxj();
					if (pRaw) {
						(*pRaw) = (*pChGeom);
						m_acgRaw.Add(pRaw);
					}
				}
				m_sHdwChnlModuleName = _T("Wireless21C EEG System");

			}
			break;
		default:
			ASSERT(false);

	}
	//

	//EKG and EOG;
	for (int c = 0; c < 4; c++) {
		CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
		if (!pChGeom) goto ErrorEnd;
		pChGeom->nGeoType = GEOM_EEG_ELTD;
		pChGeom->geom.pEetd = new CEEGelectrodexj();
		if (!pChGeom->geom.pEetd) goto ErrorEnd;
		if (c < 2) {
			pChGeom->geom.pEetd->m_sGivenName = _T("EKG");
			pChGeom->geom.pEetd->m_nChannelType = CHNL_TYPE_EKG_CH;
		} else {
			pChGeom->geom.pEetd->m_sGivenName = _T("EOG");
			pChGeom->geom.pEetd->m_nChannelType = CHNL_TYPE_EOG_CH;
		}
		m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);

		CAcqChnlGeomxj* pRaw = new CAcqChnlGeomxj();
		if (pRaw) {
			(*pRaw) = (*pChGeom);
			m_acgRaw.Add(pRaw);
		}
	}

	//Stimulus;
	CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
	if (!pChGeom) goto ErrorEnd;
	pChGeom->nGeoType = GEOM_STIM_TRIG;
	pChGeom->geom.pStimTrig = new CStimTrigxj();
	if (!pChGeom->geom.pStimTrig) goto ErrorEnd;
	pChGeom->geom.pStimTrig->m_sName = _T("Stim");
	pChGeom->geom.pStimTrig->m_nStimChnlType = CHNL_TYPE_STIM_DIGITAL;
	m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);

	CAcqChnlGeomxj* pRaw = new CAcqChnlGeomxj();
	if (pRaw) {
		(*pRaw) = (*pChGeom);
		m_acgRaw.Add(pRaw);
	}

	m_pStimTrig = pChGeom->geom.pStimTrig; //easy to control?

	m_uDeviceType = nDeviceType;

	return true;

ErrorEnd:

	return false;
	/*
	//if (IDYES == AfxMessageBox(_T("Hardware mode is not supported,use default module?"), MB_YESNO)) {
	//	int nChnlTotal = 8;
	//	m_nChnlCrnt = 0;
	//	for (int c = 0; c < nChnlTotal; c++) {
	//		CAcqChnlGeomxj* pChGeom = new CAcqChnlGeomxj();
	//		if (!pChGeom) goto ErrorEnd;
	//		pChGeom->nGeoType = GEOM_MEG_SNSR;
	//		pChGeom->geom.pMsns = new CMEGSensorxj();
	//		if (!pChGeom->geom.pMsns) goto ErrorEnd;
	//		pChGeom->geom.pMsns->m_sNameRaw = pChGeom->geom.pMsns->m_sNameRaw = HDW_MOPM21[c].sName;
	//		pChGeom->geom.pMsns->m_nChannelType = CHNL_TYPE_MEG_SNSR;
	//		pChGeom->geom.pMsns->setSnsPos(MESNS_HDW_MODE_OPM, 0, HDW_MOPM21[c].dPosX, HDW_MOPM21[c].dPosY, HDW_MOPM21[c].dPosZ);
	//		m_chnlGeomAry.Add(pChGeom);//m_pChnlGeom.Add(pChGeom);

	//		CAcqChnlGeomxj* pRaw = new CAcqChnlGeomxj();
	//		if (pRaw) {
	//			(*pRaw) = (*pChGeom);
	//			m_acgRaw.Add(pRaw);
	//		}
	//	}
	//	m_sHdwChnlModuleName = _T("AM21 MEG System");

	//} else {
	//	return false;
	//}
	*/
}
