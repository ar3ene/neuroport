#pragma once 

class  AFX_EXT_CLASS CPhRxFloatSet // : public CObject 
{
public:
	CPhRxFloatSet();
	virtual ~CPhRxFloatSet();

public:
	CPhRxFloatSet& operator =(CPhRxFloatSet &phRx);

public:
	double m_fLX, m_fLY, m_fLZ;  //x, y, z 3D coordinates points;
	double m_fA, m_fE, m_fR;     //Azimuth=Rx, Elevation=Ry and Roll =Rz for orientation;
	int m_nRxID;
	int m_nMark;

	double m_fAz, m_fEl, m_fRo, m_fQ4;
	double m_fDcx[3], m_fDcy[3], m_fDcz[3]; //direction cosine matrix;

	BYTE m_bSetPos;
	BYTE m_bSetOrn;
	BYTE m_bSetQua;
	BYTE m_bSetDcm;

	CString m_sDataTxt;

private:
	int serialize202111(CArchive& ar);
public:
	int serializex(CArchive& ar);
	int serialize(CArchive& ar);
	int zeroPt(void);
	int isSamePt(const CPhRxFloatSet* p1, const CPhRxFloatSet* p2);
	int changePositionUnit(double dR);
	int normalizeDirection(void);
	void traceData(void);

};

