#pragma once

#include  "DigitData7Display3D.h"
//#include "Transformxj.h"	// Added by ClassView



class AFX_EXT_CLASS CDigitData8Input : public CDigitData7Display3D  
{
public:
	CDigitData8Input();
	virtual ~CDigitData8Input();
private:
	float m_fInputHCx, m_fInputHCy, m_fInputHCz;

public:
	//CString m_sLastInput;
	//
   	int readANSI(CArchive& ar, CString& sFind);

public:
 	int addInputRawData2TrackPoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);
	int addInputRawData2SensorPoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);
	int addInputRawData2ShapePoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);
	int addInputRawData2FiducialPoints(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);

};
 