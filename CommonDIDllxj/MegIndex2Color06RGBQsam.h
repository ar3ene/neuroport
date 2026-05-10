#pragma once
#include "megindex2color04rgbq.h"
class AFX_EXT_CLASS CMegIndex2Color06RGBQsam : public CMegIndex2Color04RGBQ
{
public:
	CMegIndex2Color06RGBQsam(void);
	~CMegIndex2Color06RGBQsam(void);
public:
	RGBQUAD  m_Color768SAMH[768];
	RGBQUAD  m_Color768SAML[768];

	RGBQUAD  m_Color256SAMH[256];
	RGBQUAD  m_Color256SAML[256];

	RGBQUAD  m_Color256R[256];
	RGBQUAD  m_Color256B[256];
	RGBQUAD  m_Color256G[256];

	RGBQUAD  m_Color256BG[256];
	RGBQUAD  m_Color256BR[256];

	//continue color map;
	RGBQUAD  m_ColorWV256Gry[256];
	RGBQUAD  m_ColorWV512[512];
	RGBQUAD  m_ColorWV768[768];
	RGBQUAD  m_ColorWV1024[1024];

};

