#include "stdafx.h"
#include "ExgDeviceBciOpenDaisy.h"

	//{ _T("FZ"), -5.10071, 63.15979, 134.61945, CHNL_TYPE_EEG_SNSR },
	//{ _T("CZ"), -7.43439, -14.09561, 151.83792, CHNL_TYPE_EEG_SNSR },
	//{ _T("PZ"), -3.71292, -80.86029, 111.62399, CHNL_TYPE_EEG_SNSR },

CExgDeviceBciOpenDaisy::CExgDeviceBciOpenDaisy()
{
	m_uDeviceType = HDWR_COM_OPENBCI_DAISY;
 	m_dSamplingRate = 125;
	m_nState = HWSTATE_IDLE;
}
// destructor
CExgDeviceBciOpenDaisy::~CExgDeviceBciOpenDaisy()
{
	//LogDetailedInfo("Destructing OpenBCI + Daisy device...");
}

// default: ultracortex positions
int CExgDeviceBciOpenDaisy::makeAcgSns(DEVICE_LINK_TYPE nDeviceType)
{
	
	cleanGeom();
	for (int i = 0; i < 16; i++) {
		if(!addSns(OPENBCI_DAISY[i].sName, GEOM_EEG_ELTD, true)) return false;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[0] = OPENBCI_DAISY[i].dPosX;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[1] = OPENBCI_DAISY[i].dPosY;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[2] = OPENBCI_DAISY[i].dPosZ;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_nChannelType = OPENBCI_DAISY[i].nChnlType;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->setAcqElcParam(&OPENBCI_DAISY[i]);

		OPENBCIPARAMV1* pParam = new OPENBCIPARAMV1();
		if (!pParam) return false;
		pParam->pAcqChnl = m_chnlGeomAry[m_nChnlCrnt]; //cross-references;
		m_chnlGeomAry[m_nChnlCrnt]->pExData = pParam;
		m_chnlGeomAry[m_nChnlCrnt]->nExSize = sizeof(OPENBCIPARAMV1);
		m_chnlGeomAry[m_nChnlCrnt]->nExType = ACQ_DRIVER_OPENBCICOM;

		(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);
	}


	//accelerator;
	addSns("AccLft", GEOM_SNS_ACC, true);
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_LEFT;
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_LEFT;
	(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);

	addSns("AccUp", GEOM_SNS_ACC, true);
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_UP;
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_UP;
	(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);

	addSns("AccfWD", GEOM_SNS_ACC, true);
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_FORWARD;
	m_chnlGeomAry[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_FORWARD;
	(*m_acgRaw[m_nChnlCrnt]) = (*m_chnlGeomAry[m_nChnlCrnt]);

	return true;
	//addSns("P3", GEOM_EEG_ELTD,true);
	//addSns("P4", GEOM_EEG_ELTD,true);
	//addSns("Oz", GEOM_EEG_ELTD,true);
	//addSns("Fz", GEOM_EEG_ELTD,true);
	//addSns("T5", GEOM_EEG_ELTD,true);
	//addSns("T6", GEOM_EEG_ELTD,true);
	//addSns("F3", GEOM_EEG_ELTD,true);
	//addSns("F4", GEOM_EEG_ELTD,true);
	//addSns("T3", GEOM_EEG_ELTD,true);
	//addSns("T4", GEOM_EEG_ELTD,true);
	//addSns("C3", GEOM_EEG_ELTD,true);
	//addSns("C4", GEOM_EEG_ELTD,true);
	//addSns("Cz", GEOM_EEG_ELTD,true);
	//addSns("O1", GEOM_EEG_ELTD,true);
	//addSns("O2", GEOM_EEG_ELTD,true);
	//addSns("Pz", GEOM_EEG_ELTD,true);
	//mElectrodes.Clear();
	//mElectrodes.Reserve(16);

	//mElectrodes.Add(ee.GetElectrodeByID("P3"));
	//mElectrodes.Add(ee.GetElectrodeByID("P4"));
	//mElectrodes.Add(ee.GetElectrodeByID("Oz"));
	//mElectrodes.Add(ee.GetElectrodeByID("Fz"));
	//mElectrodes.Add(ee.GetElectrodeByID("T5"));
	//mElectrodes.Add(ee.GetElectrodeByID("T6"));
	//mElectrodes.Add(ee.GetElectrodeByID("F3"));
	//mElectrodes.Add(ee.GetElectrodeByID("F4"));
	//mElectrodes.Add(ee.GetElectrodeByID("T3"));
	//mElectrodes.Add(ee.GetElectrodeByID("T4"));
	//mElectrodes.Add(ee.GetElectrodeByID("C3"));
	//mElectrodes.Add(ee.GetElectrodeByID("C4"));
	//mElectrodes.Add(ee.GetElectrodeByID("Cz"));
	//mElectrodes.Add(ee.GetElectrodeByID("O1"));
	//mElectrodes.Add(ee.GetElectrodeByID("O2"));
	//mElectrodes.Add(ee.GetElectrodeByID("Pz"));
}
