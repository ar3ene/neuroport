#include "stdafx.h"
#include "MisceSnsr09File.h"


CMisceSnsr09File::CMisceSnsr09File()
{
}


CMisceSnsr09File::~CMisceSnsr09File()
{
}

int CMisceSnsr09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20090701;
	DWORD   version = 20200210;
	CString magcod = _T("MISCESNSRXJ");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (serializexj20200210(ar)) return true;

		//if (this->serializexj20090701(ar)) {
		//	//ar.Flush();
		//	return true;
		//} else {
		//	return false;
		//}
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
			case   20200210:
				return serializexj20200210(ar);
				break;
			case 20090701:
				return this->serializexj20090701(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong file format!!?"));
				return false;
		}

	}
	return false;
}

int CMisceSnsr09File::serializexj20090701(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << this->m_sName;
	} else {
		ar >> this->m_sName;
	}
	return true;
}


int CMisceSnsr09File::serializexj20200210(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_nGeomType;

		ar << this->m_sName;
	} else {
		ar >> m_nGeomType;

		ar >> this->m_sName;
	}
	return true;
}
