#pragma once
#include "SeegProbe.h"

class AFX_EXT_CLASS CSeegProbe09File : public CSeegProbe
{
public:
	CSeegProbe09File();
	~CSeegProbe09File();
public:
	int serializexj(CArchive& ar);
private:
	int serialize20160216(CArchive& ar);
	int serialize20170923(CArchive& ar);
};

