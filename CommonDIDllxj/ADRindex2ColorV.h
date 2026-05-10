#pragma once
#include "ADRindex2ColorRGBQ4Bitmap.h"

class   AFX_EXT_CLASS CADRindex2ColorV : public CADRindex2ColorRGBQ4Bitmap
{
public:
	CADRindex2ColorV(void);
	~CADRindex2ColorV(void);
public:
	COLORREF  m_cR126[126];
	COLORREF  m_cR2BG[126];

	COLORREF  m_cG126[126];
	COLORREF  m_cG2RB[126];

	COLORREF  m_cB126[126];
	COLORREF  m_cB2RG[126];



};
