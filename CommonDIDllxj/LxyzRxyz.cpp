

#include "stdafx.h"
#include "LxyzRxyz.h"
#include <math.h>
 

CLxyzRxyz::CLxyzRxyz()
{
	zeroPt();
	//this->m_fLX = 0;
	//this->m_fLY = 0;
	//this->m_fLZ = 0;

	//this->m_fRX = 0;
	//this->m_fRY = 0;
	//this->m_fRZ = 0;

	//this->m_nMark=false;
	//
	//this->m_fAz = 0.0;
	//this->m_fEl = 0.0;
	//this->m_fRo = 0.0;
	//this->m_fQ4 = 0.0;


	//this->m_fDcx = 0.0;
	//this->m_fDcy = 0.0;
	//this->m_fDcz = 0.0;
 
}

CLxyzRxyz::~CLxyzRxyz()
{

}

CLxyzRxyz& CLxyzRxyz::operator =(const CLxyzRxyz &memc)
{
	this->m_fLX = memc.m_fLX;
	this->m_fLY = memc.m_fLY;
	this->m_fLZ = memc.m_fLZ;
	this->m_nMark = memc.m_nMark;
	this->m_nRxID = memc.m_nRxID;

	this->m_fRX = memc.m_fRX;
	this->m_fRY = memc.m_fRY;
	this->m_fRZ = memc.m_fRZ;

	this->m_fAz = memc.m_fAz;
	this->m_fEl = memc.m_fEl;
	this->m_fRo =memc.m_fRo;
	this->m_fQ4 = memc.m_fQ4;

	for (int i = 0; i < 3; i++) {
		this->m_fDcx[i] = memc.m_fDcx[i];
		this->m_fDcy[i] = memc.m_fDcy[i];
		this->m_fDcz[i] = memc.m_fDcz[i];
	}

	m_sDataTxt = memc.m_sDataTxt;

	return *this;
}

int CLxyzRxyz::zeroPt()
{
	m_nMark = 0;
	this->m_nRxID = 0;

	this->m_fLX = 0;
	this->m_fLY = 0;
	this->m_fLZ = 0;
	this->m_nMark = false;
	this->m_fRX = 0;
	this->m_fRY = 0;
	this->m_fRZ = 0;

	this->m_fAz = 0.0;
	this->m_fEl = 0.0;
	this->m_fRo = 0.0;
	this->m_fQ4 = 0.0;

	for (int i = 0; i < 3; i++) {
		this->m_fDcx[i] = 0.0;
		this->m_fDcy[i] = 0.0;
		this->m_fDcz[i] = 0.0;
	}


	m_bSetPos = false;
	m_bSetOrn = false;
	m_bSetQua = false;
	m_bSetDcm = false;

	m_sDataTxt.Empty();

	return true;
}

int CLxyzRxyz::isSamePt(const CLxyzRxyz *p1, const CLxyzRxyz *p2)
{
	ASSERT(p1);
	ASSERT(p2);
	if((p1->m_fLX == p2->m_fLX) &&
		(p1->m_fLY == p2->m_fLY) &&
		(p1->m_fLZ == p2->m_fLZ)){
		return true;
	}

	return false;

}

int CLxyzRxyz::changePositionUnit(double dR)
{
	this->m_fLX *= dR;
	this->m_fLY *= dR;
	this->m_fLZ *= dR;

	return true;
}

int CLxyzRxyz::normalizeDirection(void)
{
	double r = ::sqrt(m_fRX*m_fRX +m_fRY*m_fRY+m_fRZ*m_fRZ);
	this->m_fRX /= r;
	this->m_fRY /= r;
	this->m_fRZ /= r;

	return true;
}

void CLxyzRxyz::traceData(void)
{
	TRACE("Lxyz:%f %f %f \n", m_fLX, m_fLY, m_fLZ);
	//return 0;
}

int CLxyzRxyz::serialize202111(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << this->m_nMark;
		ar << this->m_nRxID;
		ar << this->m_fLX;
		ar << this->m_fLY;
		ar << this->m_fLZ;
		ar << this->m_fRX;
		ar << this->m_fRY;
		ar << this->m_fRZ;

		ar << m_fAz;
		ar << m_fEl;
		ar << m_fRo;
		ar << m_fQ4;

		for (int i = 0; i < 3; i++) {
			ar << m_fDcx[i];
			ar << m_fDcy[i];
			ar << m_fDcz[i];
		}

		ar << m_bSetPos;
		ar << m_bSetOrn;
		ar << m_bSetQua;
		ar << m_bSetDcm;

		ar << m_sDataTxt;
	} else {
		ar >> this->m_nMark;
		ar >> this->m_nRxID;
 		ar >> this->m_fLX;
		ar >> this->m_fLY;
		ar >> this->m_fLZ;
		ar >> this->m_fRX;
		ar >> this->m_fRY;
		ar >> this->m_fRZ;

		ar >> m_fAz;
		ar >> m_fEl;
		ar >> m_fRo;
		ar >> m_fQ4;

		for (int i = 0; i < 3; i++) {
			ar >> m_fDcx[i];
			ar >> m_fDcy[i];
			ar >> m_fDcz[i];
		}

		ar >> m_bSetPos;
		ar >> m_bSetOrn;
		ar >> m_bSetQua;
		ar >> m_bSetDcm;

		ar >> m_sDataTxt;
	}
	return true;
}

int CLxyzRxyz::serialize(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << this->m_fLX;
		ar << this->m_fLY;
		ar << this->m_fLZ;
		ar << this->m_fRX;
		ar << this->m_fRY;
		ar << this->m_fRZ;
		ar << this->m_nMark;
	} else {
		ar >> this->m_fLX;
		ar >> this->m_fLY;
		ar >> this->m_fLZ;
		ar >> this->m_fRX;
		ar >> this->m_fRY;
		ar >> this->m_fRZ;
		ar >> this->m_nMark;
	}

	return true;
}

int CLxyzRxyz::serializex(CArchive& ar)
{
	DWORD version = 20211129;
 	CString sMW = "LxyzRxyz";
	if (ar.IsStoring()) {
		ar << sMW;
		ar << version;
		return serialize202111(ar);
	} else {
		ar >> sMW;
		if (0 != sMW.Compare(_T("LxyzRxyz"))) {
			::AfxMessageBox(_T("CLxyzRxyz:Wrong file format!"));
			return false;
		}
		ar >> version;
		switch (version) {
		case  20211129:
			return serialize202111(ar);
			break;
		default:
			::AfxMessageBox(_T("CLxyzRxyz:Wrong file format!"));
			return false;
		}
	}

	return true;
}
