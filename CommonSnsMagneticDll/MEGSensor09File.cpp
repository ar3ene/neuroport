#include "stdafx.h"
#include "MEGSensor09File.h"


CMEGSensor09File::CMEGSensor09File()
{
}


CMEGSensor09File::~CMEGSensor09File()
{
}

int CMEGSensor09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20080101;
	//DWORD   version = 20091117;
	//DWORD   version = 20140513;
	DWORD   version = 20200210;
	CString magcod = _T("MEGSENSORXJ");
	if (ar.IsStoring()) {
		//magcod.Serialize(ar);
		ar << magcod;
		ar << version;
		if (serialize20200210(ar)) return true;

		//if (this->serialize20140513(ar)) {
		//	//ar.Flush();
		//	return true;
		//} else {
		//	return false;
		//}
		//if(this->serialize20091117(ar)){
		//	//ar.Flush();
		//	return true;
		//}else{
		//	return false;
		//}		//ar.Close();
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not MEG sensor file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20200210:
				return serialize20200210(ar);
				break;
			case 20140513:
				return this->serialize20140513(ar);
				break;
			case 20091117:
				return this->serialize20091117(ar);
				break;
			case 20080101:
				return this->serialize20080101(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong file format!!?"));
				return false;
		}
	}

	return false;
}

int CMEGSensor09File::serialize20080101(CArchive& ar)
{
	//back compatible
	m_nHdwMode = MESNS_HDW_MODE_SQUID;
	if (!m_hdwMode.pSquid) {
		m_hdwMode.pSquid = new CMegSquidxj();
		if (!m_hdwMode.pSquid) return false;
	}
	//
	double m_dSnsGain_old = 0;//back compatible
	if (ar.IsStoring()) {
		ar << m_sNameRaw;
		ar << m_sNameShow;
		ar << m_sNameType;
		ar << m_nBkup;
		ar << m_nSnsrType;
		ar << m_hdwMode.pSquid->m_nOriginRunNum;
		ar << m_hdwMode.pSquid->m_dProperGain;// may be corrected 
		ar << m_hdwMode.pSquid->m_dqGain;
		ar << m_hdwMode.pSquid->m_dIoGain;
		ar << m_hdwMode.pSquid->m_dIoOffset;
		ar << m_hdwMode.pSquid->m_nTotalCoils;
		ar << m_hdwMode.pSquid->m_nCurrentCoils;
		ar << m_hdwMode.pSquid->m_nGradOrderNo;
		ar << m_hdwMode.pSquid->m_nStimpolarity;//add
		ar << m_hdwMode.pSquid->m_dGainRatio;// for unit change?
		ar << m_hdwMode.pSquid->m_dSnsGain;
		ar << m_hdwMode.pSquid->m_bRealCoefficient;
		ar << m_hdwMode.pSquid->m_bAdaptiveBalance;
		//int uTemp = m_nSnsrCoilType;
		ar << m_nSnsrType;//coil type in coil?

		ar << m_dSnsGain_old;
		ar << m_hdwMode.pSquid->m_dRvcb;  // the radius to the volume conductor boundary
		ar << m_hdwMode.pSquid->m_dRRvcb; // the radius to the volume conductor boundary
		ar << m_nSnsrIndex; //type id;

		for (int i = 0; i < 4; i++) {
			ar << m_dPos4[i];//sensor location is allocated for use;
			ar << m_dOrn4[i];//sensor orientation is allocated for use;
			ar << m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
			ar << m_hdwMode.pSquid->m_dOffset[i];	// Offset[] -- coil baseline array
			ar << m_hdwMode.pSquid->m_dRadius[i];	// Radius[] -- coil radius array
			ar << m_hdwMode.pSquid->m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}

		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_hdwMode.pSquid->m_megCoilDewa[i].serializexj(ar);;
			m_hdwMode.pSquid->m_megCoilHead[i].serializexj(ar);
			m_hdwMode.pSquid->m_megCoilWork[i].serializexj(ar);
		}
	} else {
		ar >> m_sNameRaw;
		ar >> m_sNameShow;
		ar >> m_sNameType;
		ar >> m_nBkup;
		ar >> m_nSnsrType;
		ar >> m_hdwMode.pSquid->m_nOriginRunNum;
		ar >> m_hdwMode.pSquid->m_dProperGain;// may be corrected 
		ar >> m_hdwMode.pSquid->m_dqGain;
		ar >> m_hdwMode.pSquid->m_dIoGain;
		ar >> m_hdwMode.pSquid->m_dIoOffset;
		ar >> m_hdwMode.pSquid->m_nTotalCoils;
		ar >> m_hdwMode.pSquid->m_nCurrentCoils;
		ar >> m_hdwMode.pSquid->m_nGradOrderNo;
		ar >> m_hdwMode.pSquid->m_nStimpolarity;//add
		ar >> m_hdwMode.pSquid->m_dGainRatio;// for unit change?
		ar >> m_hdwMode.pSquid->m_dSnsGain;
		ar >> m_hdwMode.pSquid->m_bRealCoefficient;
		ar >> m_hdwMode.pSquid->m_bAdaptiveBalance;
		//int uTemp=0;// = ;
		ar >> m_nSnsrType;//coil type in coil?
		//m_nSnsrCoilType = (MEG_CoilShapeType)uTemp;

		ar >> m_dSnsGain_old;
		ar >> m_hdwMode.pSquid->m_dRvcb;  // the radius to the volume conductor boundary
		ar >> m_hdwMode.pSquid->m_dRRvcb; // the radius to the volume conductor boundary
		ar >> m_nSnsrIndex; //type id;

		for (int i = 0; i < 4; i++) {
			ar >> m_dPos4[i];//sensor location is allocated for use;
			ar >> m_dOrn4[i];//sensor orientation is allocated for use;
			ar >> m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
			ar >> m_hdwMode.pSquid->m_dOffset[i];	// Offset[] -- coil baseline array
			ar >> m_hdwMode.pSquid->m_dRadius[i];	// Radius[] -- coil radius array
			ar >> m_hdwMode.pSquid->m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}


		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_hdwMode.pSquid->m_megCoilDewa[i].serializexj(ar);;
			m_hdwMode.pSquid->m_megCoilHead[i].serializexj(ar);
			m_hdwMode.pSquid->m_megCoilWork[i].serializexj(ar);
		}
	}


	return true;
}

int CMEGSensor09File::serialize20091117(CArchive& ar)
{
	m_nHdwMode = MESNS_HDW_MODE_SQUID;
	if (!m_hdwMode.pSquid) {
		m_hdwMode.pSquid = new CMegSquidxj();
		if (!m_hdwMode.pSquid) return false;
	}
	double m_dSnsGain_old = 0;//back compatible
	if (ar.IsStoring()) {
		ar << m_sNameRaw;
		ar << m_sNameShow;
		ar << m_sNameType;
		ar << m_nBkup;
		ar << m_nSnsrType;
		ar << m_hdwMode.pSquid->m_nOriginRunNum;
		ar << m_hdwMode.pSquid->m_dProperGain;// may be corrected 
		ar << m_hdwMode.pSquid->m_dqGain;
		ar << m_hdwMode.pSquid->m_dIoGain;
		ar << m_hdwMode.pSquid->m_dIoOffset;
		ar << m_hdwMode.pSquid->m_nTotalCoils;
		ar << m_hdwMode.pSquid->m_nCurrentCoils;
		ar << m_hdwMode.pSquid->m_nGradOrderNo;
		ar << m_hdwMode.pSquid->m_nStimpolarity;//add
		ar << m_hdwMode.pSquid->m_dGainRatio;// for unit change?
		ar << m_hdwMode.pSquid->m_dSnsGain;
		ar << m_hdwMode.pSquid->m_bRealCoefficient;
		ar << m_hdwMode.pSquid->m_bAdaptiveBalance;
		//int uTemp = m_nSnsrCoilType;
		ar << m_nSnsrType;//coil type in coil?

		ar << m_dSnsGain_old;
		ar << m_hdwMode.pSquid->m_dRvcb;  // the radius to the volume conductor boundary
		ar << m_hdwMode.pSquid->m_dRRvcb; // the radius to the volume conductor boundary
		ar << m_nSnsrIndex; //type id;

		for (int i = 0; i < 4; i++) {
			ar << m_dPos4[i];//sensor location is allocated for use;
			ar << m_dOrn4[i];//sensor orientation is allocated for use;
			ar << m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
			ar << m_hdwMode.pSquid->m_dOffset[i];	// Offset[] -- coil baseline array
			ar << m_hdwMode.pSquid->m_dRadius[i];	// Radius[] -- coil radius array
			ar << m_hdwMode.pSquid->m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}

		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_hdwMode.pSquid->m_megCoilDewa[i].serializexj(ar);;
			m_hdwMode.pSquid->m_megCoilHead[i].serializexj(ar);
			m_hdwMode.pSquid->m_megCoilWork[i].serializexj(ar);
		}
		//
		ar << m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar << m_dW12[i];
		}
	} else {
		ar >> m_sNameRaw;
		ar >> m_sNameShow;
		ar >> m_sNameType;
		ar >> m_nBkup;
		ar >> m_nSnsrType;
		ar >> m_hdwMode.pSquid->m_nOriginRunNum;
		ar >> m_hdwMode.pSquid->m_dProperGain;// may be corrected 
		ar >> m_hdwMode.pSquid->m_dqGain;
		ar >> m_hdwMode.pSquid->m_dIoGain;
		ar >> m_hdwMode.pSquid->m_dIoOffset;
		ar >> m_hdwMode.pSquid->m_nTotalCoils;
		ar >> m_hdwMode.pSquid->m_nCurrentCoils;
		ar >> m_hdwMode.pSquid->m_nGradOrderNo;
		ar >> m_hdwMode.pSquid->m_nStimpolarity;//add
		ar >> m_hdwMode.pSquid->m_dGainRatio;// for unit change?
		ar >> m_hdwMode.pSquid->m_dSnsGain;
		ar >> m_hdwMode.pSquid->m_bRealCoefficient;
		ar >> m_hdwMode.pSquid->m_bAdaptiveBalance;
		//int uTemp=0;// = ;
		ar >> m_nSnsrType;//coil type in coil?
		//m_nSnsrCoilType = (MEG_CoilShapeType)uTemp;

		ar >> m_dSnsGain_old;
		ar >> m_hdwMode.pSquid->m_dRvcb;  // the radius to the volume conductor boundary
		ar >> m_hdwMode.pSquid->m_dRRvcb; // the radius to the volume conductor boundary
		ar >> m_nSnsrIndex; //type id;

		for (int i = 0; i < 4; i++) {
			ar >> m_dPos4[i];//sensor location is allocated for use;
			ar >> m_dOrn4[i];//sensor orientation is allocated for use;
			ar >> m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
			ar >> m_hdwMode.pSquid->m_dOffset[i];	// Offset[] -- coil baseline array
			ar >> m_hdwMode.pSquid->m_dRadius[i];	// Radius[] -- coil radius array
			ar >> m_hdwMode.pSquid->m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}


		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_hdwMode.pSquid->m_megCoilDewa[i].serializexj(ar);;
			m_hdwMode.pSquid->m_megCoilHead[i].serializexj(ar);
			m_hdwMode.pSquid->m_megCoilWork[i].serializexj(ar);
		}
		ar >> m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar >> m_dW12[i];
		}
	}


	return true;
}

int CMEGSensor09File::serialize20140513(CArchive& ar)
{
	//back compatible
	m_nHdwMode = MESNS_HDW_MODE_SQUID;
	if (!m_hdwMode.pSquid) {
		m_hdwMode.pSquid = new CMegSquidxj();
		if (!m_hdwMode.pSquid) return false;
	}
	//
	if (ar.IsStoring()) {
		ar << m_nBkup;
		ar << m_sNameRaw;
		ar << m_sNameShow;
		ar << m_sNameType;

		ar << m_nChannelType;
		ar << m_nSnsrType;//coil type in coil?
		ar << m_hdwMode.pSquid->m_nOriginRunNum;

		ar << m_hdwMode.pSquid->m_dPolarity;//  
		ar << m_hdwMode.pSquid->m_dIoOffset;
		ar << m_hdwMode.pSquid->m_dGainRatio;// for unit change?
		ar << m_hdwMode.pSquid->m_dProperGain;// may be corrected 
		ar << m_hdwMode.pSquid->m_dqGain;
		ar << m_hdwMode.pSquid->m_dIoGain;
		ar << m_hdwMode.pSquid->m_dSnsGain;

		ar << m_hdwMode.pSquid->m_nGradOrderNo;
		ar << m_hdwMode.pSquid->m_nStimpolarity;//add

		ar << m_hdwMode.pSquid->m_bRealCoefficient;
		ar << m_hdwMode.pSquid->m_bAdaptiveBalance;

		ar << m_hdwMode.pSquid->m_dRvcb;  // the radius to the volume conductor boundary
		ar << m_hdwMode.pSquid->m_dRRvcb; // the radius to the volume conductor boundary
		ar << m_nSnsrIndex; //type id;


		for (int i = 0; i < 4; i++) {
			ar << m_dPos4[i];//sensor location is allocated for use;
			ar << m_dOrn4[i];//sensor orientation is allocated for use;
			ar << m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
			ar << m_hdwMode.pSquid->m_dOffset[i];	// Offset[] -- coil baseline array
			ar << m_hdwMode.pSquid->m_dRadius[i];	// Radius[] -- coil radius array
			ar << m_hdwMode.pSquid->m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}

		//
		ar << m_bW12Evaluat;
		ar << m_nIntOrder;
		ar << m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar << m_dW12[i];
		}


		ar << m_hdwMode.pSquid->m_nTotalCoils;
		ar << m_hdwMode.pSquid->m_nCurrentCoils;
		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_hdwMode.pSquid->m_megCoilDewa[i].serializexj(ar);;
			m_hdwMode.pSquid->m_megCoilHead[i].serializexj(ar);
			m_hdwMode.pSquid->m_megCoilWork[i].serializexj(ar);
		}

	} else {
		ar >> m_nBkup;
		ar >> m_sNameRaw;
		ar >> m_sNameShow;
		ar >> m_sNameType;

		ar >> m_nChannelType;
		ar >> m_nSnsrType;//coil type in coil?
		ar >> m_hdwMode.pSquid->m_nOriginRunNum;

		ar >> m_hdwMode.pSquid->m_dPolarity;//  
		ar >> m_hdwMode.pSquid->m_dIoOffset;
		ar >> m_hdwMode.pSquid->m_dGainRatio;// for unit change?
		ar >> m_hdwMode.pSquid->m_dProperGain;// may be corrected 
		ar >> m_hdwMode.pSquid->m_dqGain;
		ar >> m_hdwMode.pSquid->m_dIoGain;
		ar >> m_hdwMode.pSquid->m_dSnsGain;

		ar >> m_hdwMode.pSquid->m_nGradOrderNo;
		ar >> m_hdwMode.pSquid->m_nStimpolarity;//add

		ar >> m_hdwMode.pSquid->m_bRealCoefficient;
		ar >> m_hdwMode.pSquid->m_bAdaptiveBalance;

		ar >> m_hdwMode.pSquid->m_dRvcb;  // the radius to the volume conductor boundary
		ar >> m_hdwMode.pSquid->m_dRRvcb; // the radius to the volume conductor boundary
		ar >> m_nSnsrIndex; //type id;


		for (int i = 0; i < 4; i++) {
			ar >> m_dPos4[i];//sensor location is allocated for use;
			ar >> m_dOrn4[i];//sensor orientation is allocated for use;
			ar >> m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
			ar >> m_hdwMode.pSquid->m_dOffset[i];	// Offset[] -- coil baseline array
			ar >> m_hdwMode.pSquid->m_dRadius[i];	// Radius[] -- coil radius array
			ar >> m_hdwMode.pSquid->m_nSenseTurns[i];	// SenseTurns[] -- sense-turn array
		}

		//
		ar >> m_bW12Evaluat;
		ar >> m_nIntOrder;
		ar >> m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar >> m_dW12[i];
		}


		ar >> m_hdwMode.pSquid->m_nTotalCoils;
		ar >> m_hdwMode.pSquid->m_nCurrentCoils;
		for (int i = 0; i < MAX_COILS4SQUIDSNS; i++) {
			m_hdwMode.pSquid->m_megCoilDewa[i].serializexj(ar);;
			m_hdwMode.pSquid->m_megCoilHead[i].serializexj(ar);
			m_hdwMode.pSquid->m_megCoilWork[i].serializexj(ar);
		}

	}

	return true;
}

int CMEGSensor09File::serialize20190201(CArchive& ar)
{
	BOOL bHasHardware = false;

	if (ar.IsStoring()) {
		ar << m_nBkup;
		ar << m_sNameRaw;
		ar << m_sNameShow;
		ar << m_sNameType;
		ar << m_nChannelType;
		ar << m_nSnsrType;//coil type in coil?
		ar << m_nSnsrIndex; //type id;
		for (int i = 0; i < 4; i++) {
			ar << m_dPos4[i];//sensor location is allocated for use;
			ar << m_dOrn4[i];//sensor orientation is allocated for use;
			ar << m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
		}

		//forward inverse
		ar << this->m_bW12Evaluat;
		ar << this->m_nIntOrder;
		ar << this->m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar << m_dW12[i];
		}

		//hardware
		ar << m_nHdwMode;
		switch (m_nHdwMode) {
			case MESNS_HDW_MODE_SQUID:
				if (m_hdwMode.pSquid) {
					bHasHardware = true;
					ar << bHasHardware;
					if (!m_hdwMode.pSquid->serialize(ar)) return false;
				} else {
					bHasHardware = false;
					ar << bHasHardware;
				}
				break;
			case MESNS_HDW_MODE_OPM:
				if (m_hdwMode.pOpm) {
					bHasHardware = true;
					ar << bHasHardware;
					if (!m_hdwMode.pOpm->serialize(ar)) return false;
				} else {
					bHasHardware = false;
					ar << bHasHardware;
				}
				break;
			default:
				bHasHardware = false;
				ar << bHasHardware;
 		}
 
	} else {
		//
		cleanHardwareType();

		//
		ar >> m_nBkup;
		ar >> m_sNameRaw;
		ar >> m_sNameShow;
		ar >> m_sNameType;
		ar >> m_nChannelType;
		ar >> m_nSnsrType;//coil type in coil?
		ar >> m_nSnsrIndex; //type id;
		for (int i = 0; i < 4; i++) {
			ar >> m_dPos4[i];//sensor location is allocated for use;
			ar >> m_dOrn4[i];//sensor orientation is allocated for use;
			ar >> m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
		}

		ar >> this->m_bW12Evaluat;
		ar >> this->m_nIntOrder;
		ar >> this->m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar >> m_dW12[i];
		}

		//hardware
		ar >> m_nHdwMode;
		switch (m_nHdwMode) {
			case MESNS_HDW_MODE_SQUID:
				ar >> bHasHardware;
				if (bHasHardware) {
					m_hdwMode.pSquid = new CMegSquidxj();
					if (!m_hdwMode.pSquid) return false;
					if (!m_hdwMode.pSquid->serialize(ar)) return false;
				}
				break;
			case MESNS_HDW_MODE_OPM:
				ar >> bHasHardware;
				if (bHasHardware) {
					m_hdwMode.pOpm = new CMegOpmxj();
					if (!m_hdwMode.pOpm) return false;
					if (!m_hdwMode.pOpm->serialize(ar)) return false;
				}
				break;
			default:
 				ar >> bHasHardware;
		}


	}

	return true;
}


int CMEGSensor09File::serialize20200210(CArchive& ar)
{
	BOOL bHasHardware = false;

	if (ar.IsStoring()) {
		ar << m_nGeomType;

		ar << m_nBkup;
		ar << m_sNameRaw;
		ar << m_sNameShow;
		ar << m_sNameType;
		ar << m_nChannelType;
		ar << m_nSnsrType;//coil type in coil?
		ar << m_nSnsrIndex; //type id;
		for (int i = 0; i < 4; i++) {
			ar << m_dPos4[i];//sensor location is allocated for use;
			ar << m_dOrn4[i];//sensor orientation is allocated for use;
			ar << m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
		}

		//forward inverse
		ar << this->m_bW12Evaluat;
		ar << this->m_nIntOrder;
		ar << this->m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar << m_dW12[i];
		}

		//hardware
		ar << m_nHdwMode;
		switch (m_nHdwMode) {
			case MESNS_HDW_MODE_SQUID:
				if (m_hdwMode.pSquid) {
					bHasHardware = true;
					ar << bHasHardware;
					if (!m_hdwMode.pSquid->serialize(ar)) return false;
				} else {
					bHasHardware = false;
					ar << bHasHardware;
				}
				break;
			case MESNS_HDW_MODE_OPM:
				if (m_hdwMode.pOpm) {
					bHasHardware = true;
					ar << bHasHardware;
					if (!m_hdwMode.pOpm->serialize(ar)) return false;
				} else {
					bHasHardware = false;
					ar << bHasHardware;
				}
				break;
			default:
				bHasHardware = false;
				ar << bHasHardware;
		}

	} else {
		//
		cleanHardwareType();

		//
		ar >> m_nGeomType;

		ar >> m_nBkup;
		ar >> m_sNameRaw;
		ar >> m_sNameShow;
		ar >> m_sNameType;
		ar >> m_nChannelType;
		ar >> m_nSnsrType;//coil type in coil?
		ar >> m_nSnsrIndex; //type id;
		for (int i = 0; i < 4; i++) {
			ar >> m_dPos4[i];//sensor location is allocated for use;
			ar >> m_dOrn4[i];//sensor orientation is allocated for use;
			ar >> m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
		}

		ar >> this->m_bW12Evaluat;
		ar >> this->m_nIntOrder;
		ar >> this->m_nW12Pts;
		for (int i = 0; i < 12; i++) {
			ar >> m_dW12[i];
		}

		//hardware
		ar >> m_nHdwMode;
		switch (m_nHdwMode) {
			case MESNS_HDW_MODE_SQUID:
				ar >> bHasHardware;
				if (bHasHardware) {
					m_hdwMode.pSquid = new CMegSquidxj();
					if (!m_hdwMode.pSquid) return false;
					if (!m_hdwMode.pSquid->serialize(ar)) return false;
				}
				break;
			case MESNS_HDW_MODE_OPM:
				ar >> bHasHardware;
				if (bHasHardware) {
					m_hdwMode.pOpm = new CMegOpmxj();
					if (!m_hdwMode.pOpm) return false;
					if (!m_hdwMode.pOpm->serialize(ar)) return false;
				}
				break;
			default:
				ar >> bHasHardware;
		}


	}

	return true;
}
