#pragma once

#include "DigitData9File.h"

class AFX_EXT_CLASS CDigitDataxj : public CDigitData9File  
{
public:
	CDigitDataxj();
	virtual ~CDigitDataxj();
public:
	CDialog* m_pDlgManagerFiducal;
	CDialog* m_pDlgManagerSensor;
	CDialog* m_pDlgManagerShape;
	CDialog* m_pDlgManagerTrack;
public:
 	int showDlgDataManagerFdc();
 	int showDlgDataManagerSns();
 	int showDlgDataManagerShp();
 	int showDlgDataManagerTrk();

};
 