#include "stdafx.h"
#include "MegSquid09File.h"


CMegSquid09File::CMegSquid09File()
{
}


CMegSquid09File::~CMegSquid09File()
{
}


int CMegSquid09File::serialize(CArchive& ar)
{
	DWORD   version = 20190201;
	CString magcod = _T("MSQUIDXJ");
	if (ar.IsStoring()) {
		//magcod.Serialize(ar);
		ar << magcod;
		ar << version;
		return this->serialize20190201(ar);
 
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not MEG file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20190201:
				return this->serialize20190201(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong MSQUID file format!!?"));
				return false;
		}
	}

	return true;
}


int CMegSquid09File::serialize20190201(CArchive& ar)
{
	if (ar.IsStoring()) {
 		ar << m_nOriginRunNum;
		ar << m_dPolarity;//  
		ar << m_dIoOffset;
		ar << m_dGainRatio;// for unit change?
		ar << m_dProperGain;// may be corrected 
		ar << m_dqGain;
		ar << m_dIoGain;
		ar << m_dSnsGain;
		ar << m_nGradOrderNo;
		ar << m_nStimpolarity;//add
		ar << m_bRealCoefficient;
		ar << m_bAdaptiveBalance;
		ar << m_dRvcb;  // the radius to the volume conductor boundary
		ar << m_dRRvcb; // the radius to the volume conductor boundary
		for (int i = 0; i < 4; i++) {
			ar << m_dOffset[i];	// Offset[] -- coil baseline array
			ar << m_dRadius[i];	// Radius[] -- coil radius array
			ar << m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}
		//ar << this->m_bW12Evaluat;
		//ar << this->m_nIntOrder;
		//ar << this->m_nW12Pts;
		//for (int i = 0; i < 12; i++) {
		//	ar << m_dW12[i];
		//}

		ar << m_bIsPlanarGrad;

		ar << m_nTotalCoils;
		ar << m_nCurrentCoils;
		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_megCoilDewa[i].serializexj(ar);;
			m_megCoilHead[i].serializexj(ar);
			m_megCoilWork[i].serializexj(ar);
		}
	} else {
		ar >> m_nOriginRunNum;
		ar >> m_dPolarity;//  
		ar >> m_dIoOffset;
		ar >> m_dGainRatio;// for unit change?
		ar >> m_dProperGain;// may be corrected 
		ar >> m_dqGain;
		ar >> m_dIoGain;
		ar >> m_dSnsGain;
		ar >> m_nGradOrderNo;
		ar >> m_nStimpolarity;//add
		ar >> m_bRealCoefficient;
		ar >> m_bAdaptiveBalance;
		ar >> m_dRvcb;  // the radius to the volume conductor boundary
		ar >> m_dRRvcb; // the radius to the volume conductor boundary
		for (int i = 0; i < 4; i++) {
			ar >> m_dOffset[i];	// Offset[] -- coil baseline array
			ar >> m_dRadius[i];	// Radius[] -- coil radius array
			ar >> m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}
		//ar >> this->m_bW12Evaluat;
		//ar >> this->m_nIntOrder;
		//ar >> this->m_nW12Pts;
		//for (int i = 0; i < 12; i++) {
		//	ar >> m_dW12[i];
		//}

		ar >> m_bIsPlanarGrad;

		ar >> m_nTotalCoils;
		ar >> m_nCurrentCoils;
		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_megCoilDewa[i].serializexj(ar);;
			m_megCoilHead[i].serializexj(ar);
			m_megCoilWork[i].serializexj(ar);
		}
	}

	return true;
}
