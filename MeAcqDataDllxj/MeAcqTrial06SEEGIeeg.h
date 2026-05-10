#pragma once
#include "MeAcqTrial03Montage.h"

class AFX_EXT_CLASS CMeAcqTrial06SEEGIeeg : public CMeAcqTrial03Montage
{
public:
	CMeAcqTrial06SEEGIeeg();
	~CMeAcqTrial06SEEGIeeg();
public:
	int cleanSeegProbe();
	CSeegProbexj* getSeegProbe(int nId);
	int getSeegProbeCrntID();
	int deleteSeegProbe(int nId);
	int addSeegProbe(CSeegProbexj* pSeegProbe);
};

