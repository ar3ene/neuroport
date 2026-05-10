#include "stdafx.h"
#include "SensorAccelerator09File.h"


CSensorAccelerator09File::CSensorAccelerator09File()
{
}


CSensorAccelerator09File::~CSensorAccelerator09File()
{
}


int CSensorAccelerator09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20090701;
	DWORD   version = 200200210;
	CString magcod = _T("ACCELERATOR");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (this->serializexj20200428(ar)) return true;
		//if (this->serializexj20090701(ar)) return true;

	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not miscellanea sensor file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 200200210:
				return serializexj20200428(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong accelerator file format!!?"));
				return false;
		}

	}
	return false;
}


int CSensorAccelerator09File::serializexj20200428(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << m_nGeomType;

		ar << m_nAccDir;
 
		ar << this->m_sName;
		ar << this->m_sInfo;
 	} else {
		ar >> m_nGeomType;

		ar >> m_nAccDir;

		ar >> this->m_sName;
		ar >> this->m_sInfo;
		 
	}
	return true;
}
