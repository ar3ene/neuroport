#pragma once
#include "MeAcqTrial09File.h"
class AFX_EXT_CLASS CMeAcqTrial09FileB : public CMeAcqTrial09File
{
public:
	CMeAcqTrial09FileB();
	~CMeAcqTrial09FileB();
public:
	int saveTrialData4Acq(CString& sPath, CString& sDir);
	int openTrialData4Acq(CString& sPath);
	int saveTrialData(CString& sPath, const CDocument* pDoc, CString sMainPath, bool bMakeNew);
	int openTrialAcq(CString& sPath, CString& sDir);
	int serializexj(CArchive& ar);

public:
	int exportMEGData2TxtFile(CFile& file, int nChannel, __int64 nSelectB, __int64 nSelectE, BOOL bSelect);
	int exportSnsrInf2TxtFile(CFile& file);

protected:
	int _01serializeAcqTralBasic(CArchive& ar);
	int _02serializeAcqTralChnls(CArchive& ar);
	int _05serializeAcqTrigMarks(CArchive& ar);
	int _06serializeAcqTrialHeadLocation(CArchive& ar);
	int _11serializeAcqMontages(CArchive& ar);
	int _13serializeAcqSeegProbe(CArchive& ar);
private:
	int serializexj20200727(CArchive& ar);

};

