#include "stdafx.h"
#include "ExgDeviceBciOpenCyton.h"


CExgDeviceBciOpenCyton::CExgDeviceBciOpenCyton() //CExgDriver* driver)
	//:CExgDeviceBci(driver)
{
	m_uDeviceType = HDWR_COM_OPENBCI_CYTON;

	m_dSamplingRate = 250;
	m_nState = HWSTATE_IDLE;

//	acgSns2chnl();
}


CExgDeviceBciOpenCyton::~CExgDeviceBciOpenCyton()
{
 
		//LogDetailedInfo("Destructing OpenBCI headset ...");
}

// get the available electrodes of the neuro headset
int CExgDeviceBciOpenCyton::makeAcgSns(DEVICE_LINK_TYPE nDeviceType)
{
	
	cleanGeom();
	for (int i = 0; i < 8; i++) {
		addSns(OPENBCI_CYTON[i].sName, GEOM_EEG_ELTD, true);
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[0] = OPENBCI_CYTON[i].dPosX;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[1] = OPENBCI_CYTON[i].dPosY;
		//m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_dPos4[2] = OPENBCI_CYTON[i].dPosZ;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->m_nChannelType= OPENBCI_CYTON[i].nChnlType;
		m_chnlGeomAry[m_nChnlCrnt]->geom.pEetd->setAcqElcParam(&OPENBCI_CYTON[i]);

		m_chnlGeomAry[m_nChnlCrnt]->pExData = new OPENBCIPARAMV1();
		if (!m_chnlGeomAry[m_nChnlCrnt]->pExData) return false;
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



	//m_acgRaw[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_LEFT;
	//m_acgRaw[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_LEFT;
	//m_acgRaw[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_UP;
	//m_acgRaw[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_UP;
	//m_acgRaw[m_nChnlCrnt]->geom.pAcc->m_nAccDir = ACCLT_DIR_FORWARD;
	//m_acgRaw[m_nChnlCrnt]->geom.pAcc->m_nChnltype = CHNL_TYPE_ACCELERAT + ACCLT_DIR_FORWARD;


	//addSns("Fp1", GEOM_EEG_ELTD, true);
	//addSns("Fp2", GEOM_EEG_ELTD, true);
	//addSns("C5", GEOM_EEG_ELTD, true);
	//addSns("C6", GEOM_EEG_ELTD, true);
	//addSns("P7", GEOM_EEG_ELTD, true);
	//addSns("P8", GEOM_EEG_ELTD, true);
	//addSns("O1", GEOM_EEG_ELTD, true);
	//addSns("O2", GEOM_EEG_ELTD, true);
	//mElectrodes.Clear();
	//mElectrodes.Reserve(8);

	//mElectrodes.Add(ee.GetElectrodeByID("Fp1"));
	//mElectrodes.Add(ee.GetElectrodeByID("Fp2"));
	//mElectrodes.Add(ee.GetElectrodeByID("C5"));
	//mElectrodes.Add(ee.GetElectrodeByID("C6"));
	//mElectrodes.Add(ee.GetElectrodeByID("P7"));
	//mElectrodes.Add(ee.GetElectrodeByID("O1"));
	//mElectrodes.Add(ee.GetElectrodeByID("O2"));
	//mElectrodes.Add(ee.GetElectrodeByID("P8"));
}

