#pragma once
#include "AmOpm.h"

class AFX_EXT_CLASS CMagVapor09File : public CMagVapor {
public:
	CMagVapor09File();
	~CMagVapor09File();
public:
	int serializexj(CArchive& ar);
private:
	int serialize20190121(CArchive& ar);

};

