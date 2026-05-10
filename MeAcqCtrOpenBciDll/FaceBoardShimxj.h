#pragma once
#include "FaceBoardShim09Acq.h"

class AFX_EXT_CLASS CFaceBoardShimxj : public CFaceBoardShim09Acq
{
public:
	CFaceBoardShimxj();
	~CFaceBoardShimxj();
public:
	CDialog* m_pDlgSetupOpenBciWifi;

public:
	int wifiSetup(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData);

	int setCombSamplingRate(CComboBox& cmbSr);
	int showDlgOpenBciSetting(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData);
};

/*


OpenBCI Specific Data
Special Channels for OpenBCI Cyton Based Boards
Cyton - based boards from OpenBCI support different output formats, described here.

For Cyton based boards, we add Cyton End byte to a first channel from :

get_other_channels(board_id)
If Cyton End byte is equal to 0xC0 we add accel data.To get rows which contain accel data use :

get_accel_channels(board_id)
If Cyton End byte is equal to 0xC1 we add analog data.To get rows which contain analog data use :

get_analog_channels(board_id)
For analog data, we return int32 values.But since from low level API, we return double array, these values are converted to double without any changes.

Also we add raw unprocessed bytes to the second and next channels returned by :

get_other_channels(board_id)
If Cyton End Byte is outside this range, we drop the entire package.

*/