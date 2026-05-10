#include "stdafx.h"
#include "MeAcqData01Localize02Eeg.h"


CMeAcqData01Localize02Eeg::CMeAcqData01Localize02Eeg()
{
}


CMeAcqData01Localize02Eeg::~CMeAcqData01Localize02Eeg()
{
}


int CMeAcqData01Localize02Eeg::setEegFiducialPts(CPtrArray* pEa)
{
	if (!pEa) return false;

	//for EEG, there is only one measurement;

	int nTotal = pEa->GetSize();
	int match = 0;
	CString sName, sStd;
	for (int f = 0; f <= MIX_FIDUCIAL_PT_BOTTOM; f++) {

		sName = m_fidEegWk.NLRITB[f].m_sName;
		sName.MakeLower();


		for (int i = 0; i < nTotal; i++) {
			ELCTD_POS_NAME_PXYZ* pee = (ELCTD_POS_NAME_PXYZ*)pEa->GetAt(i);
			if (!pee) continue;

			sStd = pee->sName;
			sStd.MakeLower();
			if (-1 != sName.Find(sStd)) {
				m_fidEegWk.NLRITB[f].m_posXYZW[0] = pee->dPosX;
				m_fidEegWk.NLRITB[f].m_posXYZW[1] = pee->dPosY;
				m_fidEegWk.NLRITB[f].m_posXYZW[2] = pee->dPosZ;
				match++;
				break;
			}
		}
	}

	if (match >= 3) {
		this->m_fidEegRaw = this->m_fidEegWk;
	}

	return match;
}


int CMeAcqData01Localize02Eeg::setupFiducialPtsEeg(int nID)
{

	return m_fidEegWk.setUpFiducialPoint(nID);

	//return 0;
}


CFiducialxj* CMeAcqData01Localize02Eeg::getFidWorkEeg()
{
	return &m_fidEegWk;
}
