#pragma once
#define SPLOG_COLOR 3
 

class  AFX_EXT_CLASS CStaticSerialPortLog : public CStatic
{
// Construction
public:
	CStaticSerialPortLog();
	virtual ~CStaticSerialPortLog();
protected:
	DECLARE_MESSAGE_MAP()

public:
	int m_nColorStage;
	COLORREF m_colorA[SPLOG_COLOR];
	COLORREF m_colorB[SPLOG_COLOR];
	COLORREF m_colorC[SPLOG_COLOR];
 	int m_nColorType;

	//friend class CDlgDigitDataAcquirePolhemus;
	//friend class CDlgDigitDataAcquirePolhemus;
public:
	int set3Colors(int i, COLORREF c1 , COLORREF c2 , COLORREF c3);
	int drawFlag(CDC& dc, CRect& r, COLORREF* pCA);
public:
	afx_msg void OnPaint();

};
 