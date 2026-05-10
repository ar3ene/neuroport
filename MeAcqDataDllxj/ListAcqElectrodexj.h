#pragma once

#include "ListAcqElectrode.h"

class CListAcqElectrodexj : public CListAcqElectrode
{
	DECLARE_DYNAMIC(CListAcqElectrodexj)

public:
	CListAcqElectrodexj();
	virtual ~CListAcqElectrodexj();

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);

};


