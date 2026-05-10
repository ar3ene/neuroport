#pragma once
#include "EEGelectrode09File.h"

class  AFX_EXT_CLASS CEEGelectrodexj :public CEEGelectrode09File
{
public:
	CEEGelectrodexj(void);
	CEEGelectrodexj(const char* name, double theta, double phi);
	~CEEGelectrodexj(void);
public:
	CEEGelectrodexj& operator=(const CEEGelectrodexj& ei);
	int setupElectrode();
};
