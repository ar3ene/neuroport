#pragma once
#include "coordinateprocess02md.h"
class AFX_EXT_CLASS  CCoordinateProcess03Neuromag_CTF : public CCoordinateProcess02MD
{
public:
	CCoordinateProcess03Neuromag_CTF(void);
	~CCoordinateProcess03Neuromag_CTF(void);
public:
	int setCtfPosOri(double* pPos, double* pOri, int coordFrame);
};

