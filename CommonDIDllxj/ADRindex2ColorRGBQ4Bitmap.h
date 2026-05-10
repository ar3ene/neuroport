#pragma once
#include "adrindex2color.h"
class AFX_EXT_CLASS CADRindex2ColorRGBQ4Bitmap : public CADRindex2Color
{
public:
	CADRindex2ColorRGBQ4Bitmap(void);
	~CADRindex2ColorRGBQ4Bitmap(void);
public:
  	//with Marks for MSL
	RGBQUAD** m_ppRGBQ256M;//BITMAPINFO->RGBQUAD (0xFFrrggbb); //up to 15 mark: gray, red, blue, green, (red/2. blue/2), (red,blue/2.0), (red, blue), (red/2, green/2), (red, green/2.), (red,green),(blue/2,green/2), (blue, green/2), blue,green), (red, green/2, blue/2), (red, green, blue/2);
	//RGBQUAD** m_ppColor256M;  
	////green->red;
	RGBQUAD  m_rgbq256RF[256];
	//gray scale;
	RGBQUAD  m_rgbq256[256];
	//continue color map;
	RGBQUAD  m_rgbq512[512];
	RGBQUAD  m_rgbq768[768];
	RGBQUAD  m_rgbq1024[1024];

	RGBQUAD setColorRgbq(int r, int g, int b);
};
//
// typedef struct tagRGBQUAD {
//        BYTE    rgbBlue;
//        BYTE    rgbGreen;
//        BYTE    rgbRed;
//        BYTE    rgbReserved;
//} RGBQUAD;
//typedef RGBQUAD FAR* LPRGBQUAD;