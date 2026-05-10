#pragma once
#include "MarkerData02Prcs.h"

class   AFX_EXT_CLASS CMarkerData09File : public CMarkerData02Prcs
{
public:
	CMarkerData09File(void);
	~CMarkerData09File(void);

public:
	int serializexj(CArchive &ar);
protected:
	int _Zold_01Basic(CArchive& ar);  
	int _01BasicOld(CArchive& ar);
protected:
	int _01BasicNew(CArchive& ar);

private:
	int serialize_2003_3_9(CArchive &ar);
	int serialize_2003_03_20(CArchive& ar);
	int serialize20080104(CArchive& ar);
	int serialize20120618(CArchive& ar);
	int serialize20130421(CArchive& ar);
	int serialize20140516(CArchive& ar);
	int serialize20160320(CArchive& ar);
	int serialize20170701(CArchive& ar);
	int serialize20191030(CArchive& ar);
};
