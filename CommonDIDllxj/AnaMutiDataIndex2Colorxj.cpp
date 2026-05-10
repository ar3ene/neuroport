#include "stdafx.h"
#include "AnaMutiDataIndex2Colorxj.h"


CAnaMutiDataIndex2Colorxj::CAnaMutiDataIndex2Colorxj()
{
	//optimize color index RGB;
	m_i2rbg = (RGBQUAD **)::malloc(sizeof(RGBQUAD *)*(ANA_TMP_NTV_MAX));
	ASSERT(m_i2rbg);
	for (int i = 0; i < ANA_TMP_NTV_MAX; i++) {
		m_i2rbg[i] = (RGBQUAD *)::malloc(256 * sizeof(RGBQUAD));
		ASSERT(m_i2rbg[i]);

		switch (i) {
			case ANA_TEMP:
				for (int c = 0; c < 256; c++) {
					m_i2rbg[i][c].rgbBlue = 0;
					m_i2rbg[i][c].rgbGreen = 0;
					m_i2rbg[i][c].rgbRed = c;
					m_i2rbg[i][c].rgbReserved = 0;
				}
				break;
			case ANA_NATV:
				for (int c = 0; c < 256; c++) {
					m_i2rbg[i][c].rgbBlue = c;
					m_i2rbg[i][c].rgbGreen = 0;
					m_i2rbg[i][c].rgbRed = 0;
					m_i2rbg[i][c].rgbReserved = 0;
				}
				break;
			case  ANA_RSLT:
				for (int c = 0; c < 256; c++) {
					m_i2rbg[i][c].rgbBlue = 0;
					m_i2rbg[i][c].rgbGreen = c;
					m_i2rbg[i][c].rgbRed = 0;
					m_i2rbg[i][c].rgbReserved = 0;
				}
				break;
			default:
				for (int c = 0; c < 256; c++) {
					m_i2rbg[i][c].rgbBlue = c;
					m_i2rbg[i][c].rgbGreen = c;
					m_i2rbg[i][c].rgbRed = c;
					m_i2rbg[i][c].rgbReserved = 0;
				}
		}
	}

	//color index Grgb;
	m_i2Grbg = (RGBQUAD **)::malloc(sizeof(RGBQUAD *)*(ANA_TMP_NTV_MAX));
	ASSERT(m_i2Grbg);
	for (int i = 0; i < ANA_TMP_NTV_MAX; i++) {
		m_i2Grbg[i] = (RGBQUAD *)::malloc(256 * sizeof(RGBQUAD));
		ASSERT(m_i2Grbg[i]);
		switch (i) {
			case ANA_TEMP:
				for (int c = 0; c < 256; c++) {
					m_i2Grbg[i][c].rgbBlue = c;
					m_i2Grbg[i][c].rgbGreen = c;
					m_i2Grbg[i][c].rgbRed = c;
					m_i2Grbg[i][c].rgbReserved = 0;
				}
				break;
			case ANA_NATV:
				for (int c = 0; c < 256; c++) {
					m_i2Grbg[i][c].rgbBlue = 0;
					m_i2Grbg[i][c].rgbGreen = 0;
					m_i2Grbg[i][c].rgbRed = c;
					m_i2Grbg[i][c].rgbReserved = 0;
				}
				break;
			case  ANA_RSLT:
				for (int c = 0; c < 256; c++) {
					m_i2Grbg[i][c].rgbBlue = c;
					m_i2Grbg[i][c].rgbGreen = 0;
					m_i2Grbg[i][c].rgbRed = 0;
					m_i2Grbg[i][c].rgbReserved = 0;
				}
				break;
			default:
				for (int c = 0; c < 256; c++) {
					m_i2Grbg[i][c].rgbBlue = 0;
					m_i2Grbg[i][c].rgbGreen = c;
					m_i2Grbg[i][c].rgbRed = 0;
					m_i2Grbg[i][c].rgbReserved = 0;
				}
		}
	}
}


CAnaMutiDataIndex2Colorxj::~CAnaMutiDataIndex2Colorxj()
{
	if (m_i2rbg) {
 		for (int i = 0; i < ANA_TMP_NTV_MAX; i++) {
			free(m_i2rbg[i]); 
		}
		free(m_i2rbg);
		m_i2rbg = NULL;
	}
	if (m_i2Grbg) {
 		for (int i = 0; i < ANA_TMP_NTV_MAX; i++) {
			free(m_i2Grbg[i]);
		}
		free(m_i2Grbg);
		m_i2Grbg = NULL;
	}
}
