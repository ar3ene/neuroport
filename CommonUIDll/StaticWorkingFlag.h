#pragma once

#define WORKING_FLAG_COLOR 3

#define FLAG_AUTO_SELECT     0
#define FLAG_WIDX_HORIZONTAL 1
#define FLAG_WIDX_VERTICAL   2

class AFX_EXT_CLASS CStaticWorkingFlag : public CStatic
{
	DECLARE_DYNAMIC(CStaticWorkingFlag)

public:
	CStaticWorkingFlag();
	virtual ~CStaticWorkingFlag();

protected:
	DECLARE_MESSAGE_MAP()

protected:
	int m_nColorStage;
	int m_nColorType;
	int m_flagOrientation;
	COLORREF m_colorA[WORKING_FLAG_COLOR];
	COLORREF m_colorB[WORKING_FLAG_COLOR];
	COLORREF m_colorC[WORKING_FLAG_COLOR];
public:
	int set3Colors(int i, COLORREF c1, COLORREF c2, COLORREF c3);
	int drawFlagWx(CDC& dc, CRect& r, COLORREF* pCA);
	int drawFlagHy(CDC& dc, CRect& r, COLORREF* pCA);
	int drawWx(CDC& dc, CRect& r);
	int drawHy(CDC& dc, CRect& r);

public:

	afx_msg void OnPaint();
};


