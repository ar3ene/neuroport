#pragma once
#include "MEGCoil.h"

class AFX_EXT_CLASS CMagCoil09File : public CMagCoil {
public:
	CMagCoil09File();
	~CMagCoil09File();
public:
	int serializexj(CArchive& ar);
private:
	int serialize20080102(CArchive& ar);
	int serialize20091117(CArchive& ar);
	int serialize20140513(CArchive& ar);

};

