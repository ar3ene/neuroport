#pragma once
#include "MeAcgChannel07Process.h"

class AFX_EXT_CLASS CMeAcgChannel09File : public CMeAcgChannel07Process
{
public:
	CMeAcgChannel09File();
	~CMeAcgChannel09File();
public:
	int serializeAcqxj(CArchive& ar);

public:
	int exportMEGData2TxtFile(CFile& file, __int64 nSelectB, __int64 nSelectE, BOOL bSelect);
	int exportSnsrInf2TxtFile(CFile& file);
	static int exportDouble(CFile& file, double dValue);
	static int exportDWORD(CFile& file, unsigned int uValue);
	static int exportCString(CFile& file, CString s);

protected:
 	int _01serializeAcqChnlInfo(CArchive& ar);
	int _02serializeAcqGeomHwx(CArchive& ar);
	int _03serializeAcqTimeData(CArchive& ar);
private:

	int serializeAcq20200727(CArchive& ar);
};

