#pragma once
#include "MtgUnit4IndividualRef.h"

class AFX_EXT_CLASS CMtgUnit4IndividualRefxj : public CMtgUnit4IndividualRef
{
public:
	CMtgUnit4IndividualRefxj();
	~CMtgUnit4IndividualRefxj();
public:
	CMtgUnit4IndividualRefxj& operator=(const CMtgUnit4IndividualRefxj& mu);
public:
	int serialize(CArchive& ar);
	int serialize20160704(CArchive& ar);
};

