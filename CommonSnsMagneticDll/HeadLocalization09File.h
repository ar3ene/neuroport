#pragma once
#include "HeadLocalization02Continue.h"

class  AFX_EXT_CLASS CHeadLocalization09File :public CHeadLocalization02Continue
{
public:
	CHeadLocalization09File(void);
	~CHeadLocalization09File(void);
private:
	int _01serializeFiducialPts(CArchive& ar);

private:
	int _01serializeFiducialPts20160320(CArchive& ar);
public:
	int serializexj(CArchive& ar);
};
