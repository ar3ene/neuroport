#pragma once
#include "Fiducial03Operator.h"

class  AFX_EXT_CLASS CFiducial9File :public CFiducial03Operator
{
public:
	CFiducial9File(void);
	~CFiducial9File(void);

public:
	int serialize(CArchive &ar);

private:
	int serialize20100626(CArchive &ar);
 
};
