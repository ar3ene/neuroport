#pragma once

#include "ListDigitTrack00.h"
// CListDigitTrackxj

class  AFX_EXT_CLASS  CListDigitTrackxj : public CListDigitTrack00
{
	DECLARE_DYNAMIC(CListDigitTrackxj)

public:
	CListDigitTrackxj();
	virtual ~CListDigitTrackxj();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLvnItemchanged(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	afx_msg void OnDigitrackRecordEditShow();
	afx_msg void OnUpdateDigitrackRecordEditShow(CCmdUI *pCmdUI);
	afx_msg void OnEditAddrecord();
	afx_msg void OnEditDeleterecord();
	afx_msg void OnEditLinktorecording();
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};


