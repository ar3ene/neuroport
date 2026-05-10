#pragma once
#include "Fiducial9File.h"



class AFX_EXT_CLASS CFiducialxj  : public CFiducial9File
{
public:
	CFiducialxj();
	virtual ~CFiducialxj();

public:
	CFiducialxj& operator =(const CFiducialxj &fdc);


public:
	double const compare3FiducialPts(CFiducialxj *pFD, double threshod = 0.3);
	int average2Fiducial(CFiducialxj* pFdcA, CFiducialxj* pFdcB);
	void traceFiduciaryPts();
	int traceFiduciaryOrn(void);
	int setUpFiducialPoint(int id);
};
//// Fiducialxj.h: interface for the CFiducialxj class.
////
////////////////////////////////////////////////////////////////////////
//
//#if !defined(AFX_FIDUCIALXJ_H__67B52DF2_84D8_4E96_8D20_FDCE4885A0E3__INCLUDED_)
//#define AFX_FIDUCIALXJ_H__67B52DF2_84D8_4E96_8D20_FDCE4885A0E3__INCLUDED_
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
//#endif // !defined(AFX_FIDUCIALXJ_H__67B52DF2_84D8_4E96_8D20_FDCE4885A0E3__INCLUDED_)
