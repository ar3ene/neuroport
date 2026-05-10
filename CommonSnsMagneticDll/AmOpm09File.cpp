#include "stdafx.h"
#include "AmOpm09File.h"


CMagVapor09File::CMagVapor09File()
{
}


CMagVapor09File::~CMagVapor09File()
{
}

int CMagVapor09File::serializexj(CArchive& ar)
{
 
	DWORD   version = 20190121;
	CString magcod = _T("AMOPMXJ");
	if (ar.IsStoring()) {
		//magcod.Serialize(ar);
		ar << magcod;
		ar << version;
		return this->serialize20190121(ar); 
		//ar.Flush();
 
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
			case 20190121:
				return this->serialize20190121(ar);
				break;

			default:
				::AfxMessageBox(_T("Wrong AMOPM file format!!?"));
		}
	}

	return true;
}

int CMagVapor09File::serialize20190121(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_nOpmShapeType;
 		ar << m_sTypeName;
		ar << m_bB12Evaluat;
 
		for (int i = 0; i < 4; i++) {
			ar << m_dPositionA4[i];
			ar << m_dOrientA4[i];
			ar << m_dNmlDirXYZ[i];
			ar << m_d3DVectXYRD[i];
			ar << m_dFlat2DXY[i];

			ar << m_dUnitVctX4[i];
			ar << m_dUnitVctY4[i];
			ar << m_dUnitVctZ4[i];

		}

		for (int i = 0; i < 12; i++) {
			for (int ii = 0; ii < 3; ii++) {
				ar << m_B12p[i].o[ii];
				ar << m_B12p[i].p[ii];
			}
		}

	} else {
		ar >> m_nOpmShapeType;
		ar >> m_sTypeName;
		ar >> m_bB12Evaluat;

		for (int i = 0; i < 4; i++) {
			ar >> m_dPositionA4[i];
			ar >> m_dOrientA4[i];
			ar >> m_dNmlDirXYZ[i];
			ar >> m_d3DVectXYRD[i];
			ar >> m_dFlat2DXY[i];

			ar >> m_dUnitVctX4[i];
			ar >> m_dUnitVctY4[i];
			ar >> m_dUnitVctZ4[i];
		}

		for (int i = 0; i < 12; i++) {
			for (int ii = 0; ii < 3; ii++) {
				ar >> m_B12p[i].o[ii];
				ar >> m_B12p[i].p[ii];
			}
		}

	}

	return true;
}
