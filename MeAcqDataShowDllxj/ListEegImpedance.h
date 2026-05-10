#pragma once
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"

enum IMPDNC_COLOR
{

	IMPCOLOR_NODATA = RGB(150,150,150),			//gray
	IMPCOLOR_BESTSIGNAL = RGB(49,113,89),		//dark green
	IMPCOLOR_GOODSIGNAL = RGB(184, 220, 105),	 //yellow green
	IMPCOLOR_STDSIGNAL = RGB(221, 178, 13),		  //yellow
	IMPCOLOR_LOWSIGNAL = RGB(253, 94, 52),		  //Orange
	IMPCOLOR_BADSIGNAL = RGB(224, 56, 45)		  //RED
 
};



class CListEegImpedance : public CListBox
{
	DECLARE_DYNAMIC(CListEegImpedance)

public:
	CListEegImpedance();
	virtual ~CListEegImpedance();

protected:
	DECLARE_MESSAGE_MAP()
public:
 	CMeAcqTrialxj* m_pTrial;

public:
	double convertImpedance2grade(double dMeaImp);
	COLORREF impdnc2color(double dImpdnc);
   	int updateTrialChnl(CMeAcqTrialxj* pTrial);

public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);

};


