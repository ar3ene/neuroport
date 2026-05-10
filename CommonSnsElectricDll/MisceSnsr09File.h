#pragma once
#include "MisceSnsr.h"
class  AFX_EXT_CLASS  CMisceSnsr09File : public CMisceSnsr {
public:
	CMisceSnsr09File();
	~CMisceSnsr09File();
public:
	int serializexj(CArchive& ar);
private:
	int serializexj20090701(CArchive& ar);

	int serializexj20200210(CArchive& ar);
};

