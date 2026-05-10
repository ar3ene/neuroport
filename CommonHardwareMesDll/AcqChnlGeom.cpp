#include "stdafx.h"
#include "AcqChnlGeom.h"


CAcqChnlGeom::CAcqChnlGeom()
{
	nVersion = 1.0;
	nGeoType = GEOM_NONE;
	geom.pMisc = NULL;
	bEnable = true;
	bBad = false;
	bShow = true;
	nListID = -1;

	nExSize = 0;
	nExType = ACQ_DRIVER_INVALIDE;
	pExData = NULL;

}


CAcqChnlGeom::~CAcqChnlGeom()
{
}


int CAcqChnlGeom::clean()
{
	switch (nGeoType) {
		case GEOM_MEG_SNSR:
			if (geom.pMsns) {
				delete geom.pMsns;
				geom.pMsns = NULL;
			}
			break;
		case GEOM_EEG_ELTD:
			if (geom.pEetd) {
				delete geom.pEetd;
				geom.pEetd = NULL;
			}
			break;
		case GEOM_STIM_TRIG:
			if (geom.pStimTrig) {
				delete geom.pStimTrig;
				geom.pStimTrig = NULL;
			}
			break;
		case   GEOM_MSC_INFO:
			if (geom.pMisc) {
				delete geom.pMisc;
				geom.pMisc = NULL;
			}
			break;
		case GEOM_SNS_ACC:
			if (geom.pAcc) {
				delete geom.pAcc;
				geom.pAcc = NULL;
			}
			break;
		default:
			geom.pMisc = NULL;
	}
	nGeoType = GEOM_NONE;
	return true;
}


CString CAcqChnlGeom::getGeomName()
{
	switch (nGeoType) {
		case GEOM_MEG_SNSR:
			return _T("Magnetic Sensor");
			break;
		case GEOM_EEG_ELTD:
			return _T("EEG Electrode");
			break;
		case GEOM_STIM_TRIG:
			return _T("Trigger");
			break;
		case   GEOM_MSC_INFO:
			return _T("Misc Channel");	  //Miscellany
			break;
		case GEOM_SNS_ACC:
			return _T("Acceleration sensor"); //
			break;
		default:
			return _T("Unknown Channel");
	}
}


int CAcqChnlGeom::geomSetup()
{
	switch (nGeoType) {
		case GEOM_MEG_SNSR:
			if (geom.pMsns) {
				return geom.pMsns->setupSensorOpm();  //currently only suppport OPM, SQUID is not editable
			}
			break;
		case GEOM_EEG_ELTD:
			if (geom.pEetd) {
				return geom.pEetd->setupElectrode();
			}
			break;
		case GEOM_STIM_TRIG:
			if (geom.pStimTrig) {
				return geom.pStimTrig->setupTrig();
			}
			break;
		case   GEOM_MSC_INFO:
			break;
		case   GEOM_SNS_ACC:
			break;
		default:;
	}
	return false;
}


int CAcqChnlGeom::setPosOrn(double* pdLxyzOxyz)
{
	if (!pdLxyzOxyz) return false;

	switch (nGeoType) {
		case GEOM_MEG_SNSR:
			if (geom.pMsns) {
				geom.pMsns->setSnsPos(-1, 0, pdLxyzOxyz[0], pdLxyzOxyz[1], pdLxyzOxyz[2]);
				geom.pMsns->setSnsOrn(-1, 0, pdLxyzOxyz[3], pdLxyzOxyz[4], pdLxyzOxyz[5]);
			}
			break;
		case GEOM_EEG_ELTD:
			if (geom.pEetd) {
				geom.pEetd->m_dPos4[0] = pdLxyzOxyz[0];
				geom.pEetd->m_dPos4[1] = pdLxyzOxyz[1];
				geom.pEetd->m_dPos4[2] = pdLxyzOxyz[2];
				geom.pEetd->m_dOrn4[0] = pdLxyzOxyz[3];
				geom.pEetd->m_dOrn4[1] = pdLxyzOxyz[4];
				geom.pEetd->m_dOrn4[2] = pdLxyzOxyz[5];
			}
			break;
		default:
			AfxMessageBox(_T("Not MEG/MCG or EEG/MCG sensor"));
			return false;
	}

	return true;
}

int CAcqChnlGeom::getPosOrn(double* pdLxyzOxyz)
{
	if (!pdLxyzOxyz) return false;

	switch (nGeoType) {
		case GEOM_MEG_SNSR:
			if (geom.pMsns) {
				geom.pMsns->getSnsPos(-1, 0, pdLxyzOxyz[0], pdLxyzOxyz[1], pdLxyzOxyz[2]);
				geom.pMsns->getSnsOrn(-1, 0, pdLxyzOxyz[3], pdLxyzOxyz[4], pdLxyzOxyz[5]);
			}
			break;
		case GEOM_EEG_ELTD:
			if (geom.pEetd) {
				pdLxyzOxyz[0] = geom.pEetd->m_dPos4[0];
				pdLxyzOxyz[1] = geom.pEetd->m_dPos4[1];
				pdLxyzOxyz[2] = geom.pEetd->m_dPos4[2];
				pdLxyzOxyz[3] = geom.pEetd->m_dOrn4[0];
				pdLxyzOxyz[4] = geom.pEetd->m_dOrn4[1];
				pdLxyzOxyz[5] = geom.pEetd->m_dOrn4[2];
			}
			break;
		default:
			AfxMessageBox(_T("Not MEG/MCG or EEG/MCG sensor"));
			return false;
	}

	return true;
}


int CAcqChnlGeom::getGradient()
{
	switch (nGeoType) {
		case GEOM_MEG_SNSR:
			if (geom.pMsns) {
				return geom.pMsns->getCurrentCoilID();
			}
			break;
		default:
			;
	}

	return -1;
}
