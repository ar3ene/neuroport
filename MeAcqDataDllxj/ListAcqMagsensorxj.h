#pragma once
#include "ListAcqMagsensor.h"

class CListAcqMagsensorxj : public CListAcqMagsensor
{
	DECLARE_DYNAMIC(CListAcqMagsensorxj)

public:
	CListAcqMagsensorxj();
	virtual ~CListAcqMagsensorxj();

protected:
	DECLARE_MESSAGE_MAP()

protected:
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);

};


