#pragma once

#include "ListDigitalData01.h"

// CListDigitalDataxj

class AFX_EXT_CLASS CListDigitalDataxj : public CListDigitalData01
{
	DECLARE_DYNAMIC(CListDigitalDataxj)

public:
	CListDigitalDataxj();
	virtual ~CListDigitalDataxj();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEditEdit();
	afx_msg void OnLvnItemchanged(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEditDelete();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
};


