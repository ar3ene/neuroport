#pragma once
#include "AmOpm09File.h"


class AFX_EXT_CLASS CMagVaporxj : public CMagVapor09File {
public:
	CMagVaporxj();
	~CMagVaporxj();
public:
	CMagVaporxj& operator=(const CMagVaporxj& opm);
};

