
#pragma once

class AFX_EXT_CLASS CRichInfoxj  
{
public:
	CRichInfoxj();
	virtual ~CRichInfoxj();
public:
	CDialog* m_pDlgWnd;

public:
	int cleanInfo(void);
	int setInfo(CString sInfo, int bInit);
	int setInfoTitle(CString sInfo,CString sTitle, int bInit);
	int addResult(CString sNew, BOOL bInit);
	int showRichInfo(CString info, CString wndTitle); //set sInfo show model
	int showRichInfo02(CString sInfo, CString sWndTitle);//add sInfo and show modeless;
	int showRichInfo03(void);
	CString getInfo();
	CString byte2Sz4T(float Bytes);
	int setReColor(COLORREF clBackground, COLORREF clText);
	int postMsg2addInfo(UINT uMessage, WPARAM wParam, LPARAM lParam);
};
