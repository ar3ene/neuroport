#include "stdafx.h"
#include "EEGelectrode09File.h"

CEEGelectrode09File::CEEGelectrode09File(void)
{
}

CEEGelectrode09File::~CEEGelectrode09File(void)
{
}

int CEEGelectrode09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20090701;
	//DWORD   version = 20151013;
	//DWORD   version = 20160216;
	//DWORD   version = 20170725;
	DWORD   version = 20200210;
	CString magcod = _T("EEGELECTRODESXJ");
	if (ar.IsStoring()){
		ar << magcod;
		ar << version;
		if (serialize20200210(ar)) return true;

//		if(this->serialize20170725(ar)){
///*		if(this->serialize20160216(ar)){
//		if(this->serialize20151013(ar)){*/			//ar.Flush();
//			return true;
//		}else{
//			return false;
//		}
	} else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)){
			::AfxMessageBox(_T("The opened file is not EEG electrodes file or corrupted!"));
			return false;
		}
		ar >> version;

		switch (version){
			case 20200210:
				return this->serialize20200210(ar);
				break;
			case 20170725:
				return this->serialize20170725(ar);
				break;
			case   20160216:
				return this->serialize20160216(ar);
				break;
			case 20151013:
				return this->serialize20151013(ar);
				break;
			case 20090701:
				return this->serialize20090701(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong file format!!?"));
				return false;
		}
	}

	return false;
}

int CEEGelectrode09File::serialize20090701(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << this->m_dEEGImpedance;
		for(int i=0; i < 4; i++){
			ar << this->m_dOrn4[i];
			ar << this->m_dPos4[i];
		}
		ar << this->m_nPin;
		ar << this->m_sGivenName;
		ar << this->m_sHardwareName;
	}else{
		ar >> this->m_dEEGImpedance;
		for(int i=0; i < 4; i++){
			ar >> this->m_dOrn4[i];
			ar >> this->m_dPos4[i];
		}
		ar >> this->m_nPin;
		ar >> this->m_sGivenName;
		ar >> this->m_sHardwareName;
	}
	return true;
}

int CEEGelectrode09File::serialize20151013(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar << this->m_dOrn4[i];
			ar << this->m_dPos4[i];
			ar << this->m_dLocalSphere4[i];
		}
		ar << this->m_nPin;
		ar << this->m_sGivenName;
		ar << this->m_sHardwareName;
	} else{
		ar >> this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar >> this->m_dOrn4[i];
			ar >> this->m_dPos4[i];
			ar >> this->m_dLocalSphere4[i];
		}
		ar >> this->m_nPin;
		ar >> this->m_sGivenName;
		ar >> this->m_sHardwareName;
	}
	return true;
}

int CEEGelectrode09File::serialize20160216(CArchive& ar)
{
	int m_bHasVCSnsr=0;

	if (ar.IsStoring()){
		ar << this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar << this->m_dOrn4[i];
			ar << this->m_dPos4[i];
			ar << this->m_dLocalSphere4[i];
		}
		ar << this->m_nPin;
		ar << this->m_sGivenName;
		ar << this->m_sHardwareName;

		ar << this->m_bHasEEGSnsr;
		ar << this->m_bHasMEGSnsr;
		ar << this->m_bHasMiscSnsr;
		ar << m_bHasVCSnsr;

		ar << this->m_bSetLocation;
		ar << this->m_bSetName;

		ar << this->m_nElectrodeType;
	} else{
		ar >> this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar >> this->m_dOrn4[i];
			ar >> this->m_dPos4[i];
			ar >> this->m_dLocalSphere4[i];
		}
		ar >> this->m_nPin;
		ar >> this->m_sGivenName;
		ar >> this->m_sHardwareName;

		ar >> this->m_bHasEEGSnsr;
		ar >> this->m_bHasMEGSnsr;
		ar >> this->m_bHasMiscSnsr;
		ar >>  m_bHasVCSnsr;

		ar >> this->m_bSetLocation;
		ar >> this->m_bSetName;

		ar >> this->m_nElectrodeType;
	}

	return true;
}
 
int CEEGelectrode09File::serialize20161122(CArchive& ar)
{
	int m_bHasVCSnsr = 0;

	if (ar.IsStoring()){
		ar << this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar << this->m_dOrn4[i];
			ar << this->m_dPos4[i];
			ar << this->m_dLocalSphere4[i];
		}
		ar << this->m_nPin;
		ar << this->m_sGivenName;
		ar << this->m_sHardwareName;

		ar << this->m_bHasEEGSnsr;
		ar << this->m_bHasMEGSnsr;
		ar << this->m_bHasMiscSnsr;
		ar << m_bHasVCSnsr;

		ar << this->m_bSetLocation;
		ar << this->m_bSetName;

		ar << this->m_nElectrodeType;

		//new 
		ar << m_nIeegGridStripID;

		ar << m_nSeegProbeID;
		ar << m_nConnectID;
	} else{
		ar >> this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar >> this->m_dOrn4[i];
			ar >> this->m_dPos4[i];
			ar >> this->m_dLocalSphere4[i];
		}
		ar >> this->m_nPin;
		ar >> this->m_sGivenName;
		ar >> this->m_sHardwareName;

		ar >> this->m_bHasEEGSnsr;
		ar >> this->m_bHasMEGSnsr;
		ar >> this->m_bHasMiscSnsr;
		ar >> m_bHasVCSnsr;

		ar >> this->m_bSetLocation;
		ar >> this->m_bSetName;

		ar >> this->m_nElectrodeType;

		//new 
		ar >> m_nIeegGridStripID;

		ar >> m_nSeegProbeID;
		ar >> m_nConnectID;
	}

	return true;
}
 
int CEEGelectrode09File::serialize20170725(CArchive& ar)
{
	int m_bHasVCSnsr = 0;

	if (ar.IsStoring()){
		ar << this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar << this->m_dOrn4[i];
			ar << this->m_dPos4[i];
			ar << this->m_dLocalSphere4[i];
		}
		ar << this->m_nPin;
		ar << this->m_sGivenName;
		ar << this->m_sHardwareName;
		ar << this->m_sReferenceName;

		ar << this->m_bHasEEGSnsr;
		ar << this->m_bHasMEGSnsr;
		ar << this->m_bHasMiscSnsr;
		ar << m_bHasVCSnsr;

		ar << this->m_bSetLocation;
		ar << this->m_bSetName;

		ar << this->m_nElectrodeType;

		//new 
		ar << m_nIeegGridStripID;

		ar << m_nSeegProbeID;
		ar << m_nConnectID;
	} else{
		ar >> this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++){
			ar >> this->m_dOrn4[i];
			ar >> this->m_dPos4[i];
			ar >> this->m_dLocalSphere4[i];
		}
		ar >> this->m_nPin;
		ar >> this->m_sGivenName;
		ar >> this->m_sHardwareName;
		ar >> this->m_sReferenceName;

		ar >> this->m_bHasEEGSnsr;
		ar >> this->m_bHasMEGSnsr;
		ar >> this->m_bHasMiscSnsr;
		ar >> m_bHasVCSnsr;

		ar >> this->m_bSetLocation;
		ar >> this->m_bSetName;

		ar >> this->m_nElectrodeType;

		//new 
		ar >> m_nIeegGridStripID;

		ar >> m_nSeegProbeID;
		ar >> m_nConnectID;
	}

	return true;
}


int CEEGelectrode09File::serialize20200210(CArchive& ar)
{
	//int m_bHasVCSnsr = 0;

	if (ar.IsStoring()) {
		ar << m_nGeomType;

		ar << this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++) {
			ar << this->m_dOrn4[i];
			ar << this->m_dPos4[i];
			ar << this->m_dLocalSphere4[i];
		}
		ar << this->m_nPin;
		ar << this->m_sGivenName;
		ar << this->m_sHardwareName;
		ar << this->m_sReferenceName;
 
		ar << this->m_bSetLocation;
		ar << this->m_bSetName;

		ar << this->m_nElectrodeType;

		//new 
		ar << m_nIeegGridStripID;

		ar << m_nSeegProbeID;
		ar << m_nConnectID;
	} else {
		ar >> m_nGeomType;

		ar >> this->m_dEEGImpedance;
		for (int i = 0; i < 4; i++) {
			ar >> this->m_dOrn4[i];
			ar >> this->m_dPos4[i];
			ar >> this->m_dLocalSphere4[i];
		}
		ar >> this->m_nPin;
		ar >> this->m_sGivenName;
		ar >> this->m_sHardwareName;
		ar >> this->m_sReferenceName;
 
		ar >> this->m_bSetLocation;
		ar >> this->m_bSetName;

		ar >> this->m_nElectrodeType;

		//new 
		ar >> m_nIeegGridStripID;

		ar >> m_nSeegProbeID;
		ar >> m_nConnectID;
	}

	return true;
}
