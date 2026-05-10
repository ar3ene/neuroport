#pragma once
#include "MegOpm.h"
class AFX_EXT_CLASS CMegOpm09File : public CMegOpm {
public:
	CMegOpm09File();
	~CMegOpm09File();
public:
	int serialize(CArchive& ar);
private:
	int serialize20190201(CArchive& ar);
};

