#pragma once


#include "MEGRecordInfo09File.h"

class  AFX_EXT_CLASS CMEGRecordInfoxj :public CMEGRecordInfo09File
{
public:
	CMEGRecordInfoxj(void);
	~CMEGRecordInfoxj(void);
public:
	CMEGRecordInfoxj& operator=(CMEGRecordInfoxj& ri);
};
