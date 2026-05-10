#pragma once
#include "MeAcqTrial02Process.h"

class AFX_EXT_CLASS CMeAcqTrial03Montage : public CMeAcqTrial02Process
{
public:
	CMeAcqTrial03Montage();
	~CMeAcqTrial03Montage();
private:
	int reverseMontageCrWB(); //probably, should not be used;

public:
	
	int cleanMontageStd();
 	int cleanMontageBsc();

	int cleanMontageCrInfo();
	int setMontageCr(CString sRefName, CPtrArray* ppARefs, double dDivid, int bWkBk);
	int addCopyMcrChnl(CMtgChnlIdNamexj* pChnlIdName);
	int doCommonRefSubstractW();
	int reverseMontageCrW();


	int cleanMontageIrInfo();
	int setMontageIr(CPtrArray* pMtgIr);
	int addCopyMuIr(CMtgUnit4IndividualRefxj* pMuIv);
	int doIndividualRefSubstract();
	int reverseMontageIr();
};

