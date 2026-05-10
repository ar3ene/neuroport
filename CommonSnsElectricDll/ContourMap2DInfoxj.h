#pragma once
#include "contourmap2dinfo.h"
class AFX_EXT_CLASS CContourMap2DInfoxj : public CContourMap2DInfo
{
public:
	CContourMap2DInfoxj(void);
	~CContourMap2DInfoxj(void);
public:
	int serializexj(CArchive& ar);

private:
	int serialize20151216(CArchive& ar);
};

