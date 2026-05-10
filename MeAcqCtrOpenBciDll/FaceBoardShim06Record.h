#pragma once
#include "FaceBoardShim03Setup.h"
class  AFX_EXT_CLASS CFaceBoardShim06Record :  public CFaceBoardShim03Setup
{
public:
	CFaceBoardShim06Record();
	~CFaceBoardShim06Record();
protected:
	int s0ReadCytonOld();
	int s0ReadCytonOld2();
	int s0ReadCytonOld3();

protected:
	int s0ReadCyton();
	int s0ReadDaisy();

public:

	int s0ReadStream();
};

