#pragma once
#include "MEGCoil09File.h"

class   AFX_EXT_CLASS CMagCoilxj : public CMagCoil09File
{
public:
	CMagCoilxj(void);
	~CMagCoilxj(void);

public:
	CMagCoilxj& operator =(const CMagCoilxj& coil);
};
