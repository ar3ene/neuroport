#pragma once
#include "MeNicDaq9171Driver02FindHdwr.h"
class   AFX_EXT_CLASS CMeNicDaq9171Driver03Setup :  public CMeNicDaq9171Driver02FindHdwr
{
public:
	CMeNicDaq9171Driver03Setup();
	~CMeNicDaq9171Driver03Setup();
public:
	int setupSampRate(CComboBox& com);
	double getSampRate(CComboBox& com);
	int updateDeviceLIst(CComboBox& cmbDeviceList);
	int updatePin2ChnlList(CComboBox& cmbPin2ChnlList);
};

