#include "stdafx.h"
#include "MEGCoil09File.h"


CMagCoil09File::CMagCoil09File()
{
}


CMagCoil09File::~CMagCoil09File()
{
}

int CMagCoil09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20080102;
	//DWORD   version = 20091117;
	DWORD   version = 20140513;
	CString magcod = _T("MEGCOILXJ");
	if (ar.IsStoring()) {
		//magcod.Serialize(ar);
		ar << magcod;
		ar << version;
		this->serialize20140513(ar); ar.Flush();
		//this->serialize20091117(ar);ar.Flush();
		//this->serialize20080102(ar);

		//ar.Close();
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
			case 20140513:
				this->serialize20140513(ar);
				break;
			case 20091117:
				this->serialize20091117(ar);
				break;
			case 20080102:
				this->serialize20080102(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong file format!!?"));
		}
	}

	return true;
}

int CMagCoil09File::serialize20080102(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_nNumTurns;
		ar << m_dArea;
		ar << m_dRadius;
		ar << m_dUnitRatio;
		ar << m_bEvaluated;
		ar << m_nCoilShapeType;
		ar << m_sTypeName;
		for (int i = 0; i < 4; i++) {
			ar << m_dPositionA4[i];
			ar << m_dOrientA4[i];
			ar << m_dNmlDirXYZ[i];
			ar << m_d3DVectXYRD[i];
			ar << m_dFlat2DXY[i];
		}
		for (int i = 0; i < 12; i++) {
			for (int ii = 0; ii < 3; ii++) {
				ar << m_B12p[i].o[ii];
				ar << m_B12p[i].p[ii];
			}
		}
		////
		//ar << s_IntegrationOrder;
		//ar << s_NumSegments;
		////save integration;
		//int nSize = s_IntegrationCoefs.size();
		//ar << nSize;
		//if(nSize > 0){
		//	std::vector< double >::pointer  pIC = &s_IntegrationCoefs[0];// iterator 
		//	for( int i=0; i < nSize; i++, pIC++){
		//		double tmp = *pIC;
		//		ar << tmp;
		//	}
		//}
		////save segments;
		//nSize = m_segments.size();
		//ar << nSize;
		//if(nSize > 0){
		//	std::vector< CMagCoil::SegmentRec >::pointer  pIC = &m_segments[0];// iterator 
		//	for( int i=0; i < nSize; i++, pIC++){
		//		for(int ii=0; ii < 4; ii++){
		//			ar << pIC->point[ii];
		//		}
		//		ar << pIC->weight;
		//	}
		//}


	} else {
		ar >> m_nNumTurns;
		ar >> m_dArea;
		ar >> m_dRadius;
		ar >> m_dUnitRatio;
		ar >> m_bEvaluated;
		ar >> m_nCoilShapeType;
		ar >> m_sTypeName;
		//back comptible;
		double tmp[4], tmo[4];
		for (int i = 0; i < 4; i++) {
			ar >> tmp[i];
			ar >> tmo[i];
			ar >> m_dNmlDirXYZ[i];
			ar >> m_d3DVectXYRD[i];
			ar >> m_dFlat2DXY[i];
		}
		for (int i = 0; i < 4; i++) {
			m_dPositionA4[i] = tmp[i];
			m_dOrientA4[i] = tmo[i];
		}



		for (int i = 0; i < 12; i++) {
			for (int ii = 0; ii < 3; ii++) {
				ar >> m_B12p[i].o[ii];
				ar >> m_B12p[i].p[ii];
			}
		}
		////
		//ar >> s_IntegrationOrder;
		//ar >> s_NumSegments;
		////remove all elements in  integration;
		//s_IntegrationCoefs.clear();
		//int nSize =0;
		//ar >> nSize;
		//if(nSize > 0){
		//	for( int i=0; i < nSize; i++){
		//		double tmp;
		//		ar >> tmp;
		//		s_IntegrationCoefs.push_back(tmp);// iterator 
		//		}
		//}
		////save segments;
		//m_segments.clear();
		//ar >> nSize;
		//if(nSize > 0){
		//	for( int i=0; i < nSize; i++){
		//		SegmentRec sr;
		//		for(int ii=0; ii < 4; ii++){
		//			ar >> sr.point[ii];
		//		}
		//		ar >> sr.weight;
		//		m_segments.push_back(sr);
		//	}
		//}
	}
	return true;
}

int CMagCoil09File::serialize20091117(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_nNumTurns;
		ar << m_dArea;
		ar << m_dRadius;
		ar << m_dUnitRatio;
		ar << m_bEvaluated;
		ar << m_nCoilShapeType;
		ar << m_sTypeName;
		for (int i = 0; i < 4; i++) {
			ar << m_dPositionA4[i];
			ar << m_dOrientA4[i];
			ar << m_dNmlDirXYZ[i];
			ar << m_d3DVectXYRD[i];
			ar << m_dFlat2DXY[i];
		}
		for (int i = 0; i < 12; i++) {
			for (int ii = 0; ii < 3; ii++) {
				ar << m_B12p[i].o[ii];
				ar << m_B12p[i].p[ii];
			}
		}
		////
		//ar << s_IntegrationOrder;
		//ar << s_NumSegments;
		////save integration;
		//int nSize = s_IntegrationCoefs.size();
		//ar << nSize;
		//if(nSize > 0){
		//	std::vector< double >::pointer  pIC = &s_IntegrationCoefs[0];// iterator 
		//	for( int i=0; i < nSize; i++, pIC++){
		//		double tmp = *pIC;
		//		ar << tmp;
		//	}
		//}
		////save segments;
		//nSize = m_segments.size();
		//ar << nSize;
		//if(nSize > 0){
		//	std::vector< CMagCoil::SegmentRec >::pointer  pIC = &m_segments[0];// iterator 
		//	for( int i=0; i < nSize; i++, pIC++){
		//		for(int ii=0; ii < 4; ii++){
		//			ar << pIC->point[ii];
		//		}
		//		ar << pIC->weight;
		//	}
		//}


	} else {
		ar >> m_nNumTurns;
		ar >> m_dArea;
		ar >> m_dRadius;
		ar >> m_dUnitRatio;
		ar >> m_bEvaluated;
		ar >> m_nCoilShapeType;
		ar >> m_sTypeName;

		for (int i = 0; i < 4; i++) {
			ar >> m_dPositionA4[i];
			ar >> m_dOrientA4[i];
			ar >> m_dNmlDirXYZ[i];
			ar >> m_d3DVectXYRD[i];
			ar >> m_dFlat2DXY[i];
		}
		for (int i = 0; i < 12; i++) {
			for (int ii = 0; ii < 3; ii++) {
				ar >> m_B12p[i].o[ii];
				ar >> m_B12p[i].p[ii];
			}
		}
		////
		//ar >> s_IntegrationOrder;
		//ar >> s_NumSegments;
		////remove all elements in  integration;
		//s_IntegrationCoefs.clear();
		//int nSize =0;
		//ar >> nSize;
		//if(nSize > 0){
		//	for( int i=0; i < nSize; i++){
		//		double tmp;
		//		ar >> tmp;
		//		s_IntegrationCoefs.push_back(tmp);// iterator 
		//		}
		//}
		////save segments;
		//m_segments.clear();
		//ar >> nSize;
		//if(nSize > 0){
		//	for( int i=0; i < nSize; i++){
		//		SegmentRec sr;
		//		for(int ii=0; ii < 4; ii++){
		//			ar >> sr.point[ii];
		//		}
		//		ar >> sr.weight;
		//		m_segments.push_back(sr);
		//	}
		//}
	}
	return true;
}

int CMagCoil09File::serialize20140513(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_bEvaluated;
		ar << m_dRadius;
		ar << m_dArea;
		ar << m_nNumTurns;
		ar << m_dAlpha;
		ar << m_dUnitRatio;
		ar << m_nCoilShapeType;
		ar << m_sTypeName;
		ar << m_bB12Evaluat;
		ar << m_dBaseLine;
		ar << m_dCoilSide;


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

		ar >> m_bEvaluated;
		ar >> m_dRadius;
		ar >> m_dArea;
		ar >> m_nNumTurns;
		ar >> m_dAlpha;
		ar >> m_dUnitRatio;
		ar >> m_nCoilShapeType;
		ar >> m_sTypeName;
		ar >> m_bB12Evaluat;
		ar >> m_dBaseLine;
		ar >> m_dCoilSide;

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
