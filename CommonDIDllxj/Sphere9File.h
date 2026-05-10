#pragma once
#include "sphere.h"

class  AFX_EXT_CLASS CSphere9File : public CSphere
{
public:
	CSphere9File(void);
	~CSphere9File(void);
public:
 	int serialize(CArchive &ar);

private:
	int serialize20100803(CArchive& ar);
};
