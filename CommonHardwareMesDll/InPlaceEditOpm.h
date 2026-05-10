#pragma once


#define WM_NOTIFY_DESCRIPTION_EDITED             WM_APP + 1

class CInPlaceEditChnl : public CEdit
{
	DECLARE_DYNAMIC(CInPlaceEditChnl)

public:
	CInPlaceEditChnl();
	CInPlaceEditChnl(int iItem, int iSubItem, CString sInitText);
	virtual ~CInPlaceEditChnl();

protected:
	DECLARE_MESSAGE_MAP()
private:
	int m_iItem;
	int m_iSubItem;
	CString m_sInitText;
	BOOL    m_bESC;
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);

public:
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnNcDestroy();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);


};


