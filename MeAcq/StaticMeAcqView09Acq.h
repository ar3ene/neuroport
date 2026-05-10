#pragma once

#include "StaticMeAcqView02Process.h"

class CStaticMeAcqView09Acq : public CStaticMeAcqView02Process
{
	DECLARE_DYNAMIC(CStaticMeAcqView09Acq)

public:
	CStaticMeAcqView09Acq();
	virtual ~CStaticMeAcqView09Acq();

protected:
	DECLARE_MESSAGE_MAP()
public:
	int startAcqMonit();
	int startAcqRecord();
	int stopAcq();

public:


	int storeAcq();
};


