
#pragma once
#include "MarkerData09File.h"

class   AFX_EXT_CLASS CMarkerDataxj : public CMarkerData09File 
{
public:
	CMarkerDataxj();
	virtual ~CMarkerDataxj();

public:
	CMarkerDataxj& operator =(const CMarkerDataxj &trigParm);

protected:

public:
	__int64 getAiPatternMatchRange(int nMode, double& dMin, double& dMax);
	MarkTrigClass* findSmallMk(int nMode, double dValue);
	int sort(int nSrtKey);
};
