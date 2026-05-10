// PhRxFloatSet.cpp: implementation of the CPhRxFloatSet class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "PhRxFloatSet.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CPhRxFloatSet::CPhRxFloatSet()
{
	zeroPt();

	this->m_fA = 0;
	this->m_fE = 0;
	this->m_fR = 0;
	this->m_fLX = 0;
	this->m_fLY = 0;
	this->m_fLZ = 0;

	this->m_nRxID = 0;


}

CPhRxFloatSet::~CPhRxFloatSet()
{

}

CPhRxFloatSet& CPhRxFloatSet::operator =(CPhRxFloatSet &phRx)
{
	this->m_fLX = phRx.m_fLX;
	this->m_fLY = phRx.m_fLY;
	this->m_fLZ = phRx.m_fLZ;
	this->m_nMark = phRx.m_nMark;
	this->m_nRxID = phRx.m_nRxID;

	this->m_fA = phRx.m_fA;
	this->m_fE = phRx.m_fE;
	this->m_fR = phRx.m_fR;

	this->m_fAz = phRx.m_fAz;
	this->m_fEl = phRx.m_fEl;
	this->m_fRo = phRx.m_fRo;
	this->m_fQ4 = phRx.m_fQ4;

	for (int i = 0; i < 3; i++) {
		this->m_fDcx[i] = phRx.m_fDcx[i];
		this->m_fDcy[i] = phRx.m_fDcy[i];
		this->m_fDcz[i] = phRx.m_fDcz[i];
	}

	m_sDataTxt = phRx.m_sDataTxt;

	return *this;

	//this->m_nRxID = phRx.m_nRxID;
	//this->m_fA = phRx.m_fA;
	//this->m_fE = phRx.m_fE;
	//this->m_fR = phRx.m_fR;
	//this->m_fLX = phRx.m_fLX;
	//this->m_fLY = phRx.m_fLY;
	//this->m_fLZ = phRx.m_fLZ;

	//
	//return *this;
}

int CPhRxFloatSet::serialize202111(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << this->m_nMark;
		ar << this->m_nRxID;
		ar << this->m_fLX;
		ar << this->m_fLY;
		ar << this->m_fLZ;
		ar << this->m_fA;
		ar << this->m_fE;
		ar << this->m_fR;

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
		ar >> this->m_fA;
		ar >> this->m_fE;
		ar >> this->m_fR;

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

int CPhRxFloatSet::serialize(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << this->m_fA;
		ar << this->m_fE;
		ar << this->m_fR;
		ar << this->m_fLX;
		ar << this->m_fLY;
		ar << this->m_fLZ;
		ar << this->m_nRxID;
	}else{
		ar >> this->m_fA;
		ar >> this->m_fE;
		ar >> this->m_fR;
		ar >> this->m_fLX;
		ar >> this->m_fLY;
		ar >> this->m_fLZ;
		ar >> this->m_nRxID;
	}
	return true;
}

int CPhRxFloatSet::serializex(CArchive& ar)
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

int CPhRxFloatSet::zeroPt(void)
{
	m_nMark = 0;
	this->m_nRxID = 0;

	this->m_fLX = 0;
	this->m_fLY = 0;
	this->m_fLZ = 0;
	this->m_nMark = false;
	this->m_fA = 0;
	this->m_fE = 0;
	this->m_fR = 0;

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
	//this->m_fA = 0;
	//this->m_fE = 0;
	//this->m_fR = 0;
	//this->m_fLX = 0;
	//this->m_fLY = 0;
	//this->m_fLZ = 0;

	//this->m_nRxID = 0;
	//return true;
}

int CPhRxFloatSet::isSamePt(const CPhRxFloatSet* p1, const CPhRxFloatSet* p2)
{
	ASSERT(p1);
	ASSERT(p2);
	if ((p1->m_fLX == p2->m_fLX) &&
		(p1->m_fLY == p2->m_fLY) &&
		(p1->m_fLZ == p2->m_fLZ)) {
		return true;
	}

	return false;

}

int CPhRxFloatSet::changePositionUnit(double dR)
{
	this->m_fLX *= dR;
	this->m_fLY *= dR;
	this->m_fLZ *= dR;

	return true;
}

int CPhRxFloatSet::normalizeDirection(void)
{
	double r = ::sqrt(m_fA * m_fA + m_fE * m_fE + m_fR * m_fR);
	this->m_fA /= r;
	this->m_fE /= r;
	this->m_fR /= r;

	return true;
}

void CPhRxFloatSet::traceData(void)
{
	TRACE("Lxyz:%f %f %f \n", m_fLX, m_fLY, m_fLZ);
	//return 0;
}
