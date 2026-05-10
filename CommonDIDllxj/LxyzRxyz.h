#pragma once 
//This is for track, scan and other digitization devices (e.g. Polhemus)  
#define WM_TRACK_NATIVEDATA_READY	(WM_USER + 2111)
#define WM_TRACK_RAWDATA_READY		(WM_USER + 2112)
#define WM_TRACK_DATA_STARTED	    (WM_USER + 2113)
#define WM_TRACK_DATA_INFO			(WM_USER + 2114)
#define WM_TRACK_DATA_STOPPED	    (WM_USER + 2115)
#define WM_TRACK_RAWDATA_ERROR		(WM_USER + 2116)
#define WM_TRACK_RAWDATA_WARNING	(WM_USER + 2117)
 
#define WM_TRACK_STYLUSPOX_SEND		(WM_USER + 2118)  //my message
#define WM_TRACK_UPDATE_INFOCTL		(WM_USER + 2119)  //my message

class AFX_EXT_CLASS CLxyzRxyz   
{
public:
	CLxyzRxyz();
	virtual ~CLxyzRxyz();

public:
	int m_nMark;
	int m_nRxID;

	
	double m_fLX, m_fLY, m_fLZ;	//Location;
	double m_fRX, m_fRY, m_fRZ;//Orientation;

	//Orientation Quaternion	2021, supported for Polhemus 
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
	int serialize(CArchive& ar); //obsolete
public:
	CLxyzRxyz& operator =(const CLxyzRxyz &memc);


public:

	static  int isSamePt(const CLxyzRxyz *p1, const CLxyzRxyz *p2);
	int zeroPt();
	int changePositionUnit(double dR);
	int normalizeDirection(void);
	void traceData(void);

};
//polhemus definition;
//#define WM_PI_DATA_STOPPED	    (WM_USER + 1110)
//#define WM_PI_DATA_STARTED	    (WM_USER + 1111)
//#define WM_PI_RAWDATA_READY		(WM_USER + 1112)
//#define WM_PI_RAWDATA_ERROR		(WM_USER + 1113)
//#define WM_PI_RAWDATA_WARNING	(WM_USER + 1114)
//#define WM_PI_NATIVEDATA_READY	(WM_USER + 1115)
//#define WM_PI_DATA_INFO			(WM_USER + 1116)