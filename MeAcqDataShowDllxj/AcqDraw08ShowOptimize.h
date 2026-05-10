#pragma once
#include "AcqDraw08Show.h"
class AFX_EXT_CLASS CAcqDraw08ShowOptimize : public CAcqDraw08Show {
public:
	CAcqDraw08ShowOptimize();
	~CAcqDraw08ShowOptimize();
protected:
	int drawTimeDmn_PhyscMain(CDC *pDcMain, CRect r, CMeAcqDataxj* pAryMeds);
	int drawTimeDmn_PhyscSelect(CDC *pDcSelect, CRect r, CMeAcqDataxj* pAryMeds);

public:
	int drawTimeDmnMain(CDC *pDcMain, CRect r, CMeAcqDataxj* pAryMeds);
	int drawTimeDmnSelect(CDC *pDcSelect, CRect r, CMeAcqDataxj* pAryMeds);

};

