#pragma once
#include "DigitData8InputIGS.h"

class AFX_EXT_CLASS CDigitData9File : public CDigitData8Mimport  
{
public:
	CDigitData9File();
	virtual ~CDigitData9File();
public:
	int serializePhStrSet(CArchive &ar);
	int saveAsDHSxj();
	int addDHSxj();
	int checkInportData();
	int importPolhemusTerminalLogFile();
	int importMeHsFile();
	int exportPhLogFile();
	int exportHsBchFile();
 	int _00serializeTransformParm(CArchive& ar);
private:
	int serializePhStrSet20060606(CArchive& ar);
	int serializePhStrSet20010709(CArchive &ar);
	int serializePhStrSet20010101(CArchive &ar, const int nFP);
private:
	int _01serializeFiducialPts(CArchive& ar);
	int _02serializeSensorPts(CArchive& ar);
	int _03serializeShapePts(CArchive& ar);
	int _04serializeTrackPts(CArchive& ar);

	int _06serializeDisplay3D(CArchive& ar);
	int serializePhStrSet20060626(CArchive& ar);
	int serializePhStrSet20070426(CArchive& ar);
};

	//friend class CDlgAcqPolhemusStd;
	//friend class CDlgAcqPolhemusPro;
//
//#endif // !defined(AFX_DIGITDATA9FILE_H__1732A261_109A_11D5_8621_444553540001__INCLUDED_)
