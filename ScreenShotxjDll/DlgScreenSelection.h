#pragma once
#include "MeScreenCapturexj.h"
#include "resourceScreenShotxjDll.h"

class CDlgScreenSelection : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgScreenSelection)

public:
	CDlgScreenSelection(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgScreenSelection();

// Dialog Data
	enum { IDD = IDD_SCREEN_SELECTION };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
 	CRect        m_rect;
	CRectTracker m_tracker;
	CMeScreenCapturexj* m_pMeScreenCapture;

	//int m_iScreenH;
	//int m_iScreenW;
	//CBitmap *m_pCbmScreen;
	//CBitmap *m_pCbmRect;

	BOOL b_selectRect;
	CPoint m_startPt;
	CPoint m_endPt;

public:
	virtual BOOL OnInitDialog();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);


	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	int getSelectBitmap();
	int cleanBmp();
	int screen2Bitmap();
};
