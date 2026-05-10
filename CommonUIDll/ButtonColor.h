 #pragma once

class AFX_EXT_CLASS CButtonColor : public CButton
{
// Construction
public:
	CButtonColor();
	virtual ~CButtonColor();
 
public:
	DECLARE_MESSAGE_MAP()
 
public:
	COLORREF m_color;

protected:
	afx_msg void OnPaint();

};
  