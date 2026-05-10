#pragma once
#include "megrecordinfo.h"

class   AFX_EXT_CLASS CMEGRecordInfo09File : public CMEGRecordInfo
{
public:
	CMEGRecordInfo09File(void);
	~CMEGRecordInfo09File(void);
public:
	int serialize(CArchive& ar);
private:
	int serialize0Bk(CArchive& ar);
	int serialize1Basic(CArchive& ar);
	int serialize2AcqInfo(CArchive& ar);
	int serialize3Trigger(CArchive& ar);
	int serialize4OnlineFilterNew(CArchive& ar);
	int serialize6Database(CArchive& ar);
private:
	int serialize20181223(CArchive& ar);
};
