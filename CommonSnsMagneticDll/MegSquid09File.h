#pragma once
#include "MegSquid.h"
class AFX_EXT_CLASS CMegSquid09File : public CMegSquid {
public:
	CMegSquid09File();
	~CMegSquid09File();
public:
	int serialize(CArchive& ar);
private:
 	int serialize20190201(CArchive& ar);
};

