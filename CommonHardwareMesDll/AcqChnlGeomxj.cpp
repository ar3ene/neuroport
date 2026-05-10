#include "stdafx.h"
#include "AcqChnlGeomxj.h"


CAcqChnlGeomxj::CAcqChnlGeomxj()
{
}


CAcqChnlGeomxj::~CAcqChnlGeomxj()
{
}


CAcqChnlGeomxj& CAcqChnlGeomxj::operator=(const CAcqChnlGeomxj& acg)
{
	clean();

	nVersion = acg.nVersion;
	nGeoType = acg.nGeoType;
	bEnable = acg.bEnable;
	bBad = acg.bBad;
	bShow = acg.bShow;
	nListID = acg.nListID;

	//geom.pMisc = NULL;
	switch (acg.nGeoType) {
		case GEOM_MEG_SNSR:
			if (acg.geom.pMsns) {
				geom.pMsns = new CMEGSensorxj();
				if (geom.pMsns) {
					(*geom.pMsns) = (*acg.geom.pMsns);
				}
			}
			break;
		case GEOM_EEG_ELTD:
			if (acg.geom.pEetd) {
				geom.pEetd = new CEEGelectrodexj();
				if (geom.pEetd) {
					(*geom.pEetd) = (*acg.geom.pEetd);
				}
			}
			break;
		case GEOM_STIM_TRIG:
			if (acg.geom.pStimTrig) {
				geom.pStimTrig = new CStimTrigxj();
				if (geom.pStimTrig) {
					(*geom.pStimTrig) = (*acg.geom.pStimTrig);
				}
			}
			break;
		case   GEOM_MSC_INFO:
			if (acg.geom.pMisc) {
				geom.pMisc = new CMisceSnsrxj();
				if (geom.pMisc) {
					(*geom.pMisc) = (*acg.geom.pMisc);
				}
			}
			break;
		case GEOM_SNS_ACC:
			if (acg.geom.pAcc) {
				geom.pAcc = new CSensorAcceleratorxj();
				if (geom.pAcc) {
					(*geom.pAcc) = (*acg.geom.pAcc);
				}
			}
			break;
		default:
			if (acg.geom.pMisc) {
				geom.pMisc = new CMisceSnsrxj();
				if (geom.pMisc) {
					(*geom.pMisc) = (*acg.geom.pMisc);
				}
			}
	}

	return *this;
}
