#pragma once
#define ANA_TMP_NTV_MAX 4

enum TmpNtvData
{
	ANA_NONE = -1,
	ANA_TEMP = 0,
	ANA_NATV,
	ANA_MERGTN,
	ANA_RSLT,
};

class    AFX_EXT_CLASS CAnaMutiDataIndex2Colorxj
{
public:
	CAnaMutiDataIndex2Colorxj();
	~CAnaMutiDataIndex2Colorxj();
public:

	RGBQUAD **m_i2rbg;// [ANA_TMP_NTV_MAX][256]; //three type, 256 color scale;
	RGBQUAD **m_i2Grbg;// [ANA_TMP_NTV_MAX][256]; //three type, 256 color scale;


};

