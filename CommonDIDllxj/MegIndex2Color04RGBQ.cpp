#include "stdafx.h"
#include "MegIndex2Color04RGBQ.h"


CMegIndex2Color04RGBQ::CMegIndex2Color04RGBQ(void)
{
	for(int i=0; i<255;i++){
		this->m_rgbq255[i] = CMegIndex2Color04RGBQ::indexRGBQ255Gray(i);
	}
	for(int i=0; i<765;i++){
		this->m_rgbq765[i] = CMegIndex2Color04RGBQ::indexRGBQ765(i);
	}
	for(int i=0; i<1020;i++){
		this->m_rgbq1020[i] = CMegIndex2Color04RGBQ::indexRGBQ1020(i);
	}
	m_rgbq3[0] = rgbq(0,0,0);
	m_rgbq3[1] = rgbq(90,90,90);
	m_rgbq3[2] = rgbq(255,255,255);

	this->m_irgbq2gL3[0]=rgbq(30,30,30);
	this->m_irgbq2gL3[1]=rgbq(60,60,60);
	this->m_irgbq2gL3[2]=rgbq(90,90,90);

	this->m_rgbq2gH3[0]=rgbq(130,130,130);
	this->m_rgbq2gH3[1]=rgbq(160,160,160);
	this->m_rgbq2gH3[2]=rgbq(190,190,190);
	
	this->initRGBQ512NP();
	this->initCtfColorRGBQ30();
}


CMegIndex2Color04RGBQ::~CMegIndex2Color04RGBQ(void)
{
}

RGBQUAD CMegIndex2Color04RGBQ::indexRGBQ1020(const int iColor)
{
	unsigned char r =0;
	unsigned char g =0;
	unsigned char b = 0;
		
	if(iColor <= 0){
		r=0;
		g=0;
		b=0;
	}else if(iColor <= 255){
		b = iColor;
	}
	else if((iColor > 255) && (iColor <= 255*2)){
		//b = 255;
		g = iColor - 255;
	}
	else if((iColor > 255*2) && (iColor <= 255*3)){
		//b = 255;
		//g = 255;
		r = iColor - 255*2;
	}else if(iColor <= 255*4){
		b = 255;
		g = 255;
		r = iColor - 255*3;
	}else if(iColor > 255*4){
		b = 255;
		g = 255;
		r = 255;
	}
	 RGBQUAD rgbq;
	 rgbq.rgbRed = r;
	 rgbq.rgbGreen = g;
	 rgbq.rgbBlue = b;

	 return rgbq;//RGB(r,g,b);
}

RGBQUAD CMegIndex2Color04RGBQ::indexRGBQ765(const int iColor)
{
	unsigned char r =0;
	unsigned char g =0;
	unsigned char b = 0;
	if(iColor <= 255){
		r = iColor;
	}
	else if((iColor > 255) && (iColor <= 255*2)){
		r = 255;
		g = iColor - 255;
	}
	else if(iColor > 255*2){
		r = 255;
		g = 255;
		b = iColor - 255*2;
	}

	 RGBQUAD rgbq;
	 rgbq.rgbRed = r;
	 rgbq.rgbGreen = g;
	 rgbq.rgbBlue = b;
	return rgbq;//RGB(r,g,b);
}

RGBQUAD CMegIndex2Color04RGBQ::indexRGBQ255Gray(const int iColor)
{
	unsigned char r = iColor;
	unsigned char g = iColor;
	unsigned char b = iColor;

	 RGBQUAD rgbq;
	 rgbq.rgbRed = r;
	 rgbq.rgbGreen = g;
	 rgbq.rgbBlue = b;
	return rgbq;//RGB(r,g,b);
}

int CMegIndex2Color04RGBQ::initCtfColorRGBQ30(void)
{
	// allocate space to hold m_ci30
	unsigned char r = 0;
	unsigned char g = 0;
	unsigned char b = 0;
	int i = 0;
	int mv = 255;
	for (i=0; i<5; i++){
		r=1.0*mv;
		g=1.0*mv;
		b= ((double)(5-i)/5)*mv;

		this->m_rgbq30[i].rgbRed = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbGreen = g = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbBlue = b;//= RGB(r,g,b);
	}

	for (i=5; i<10; i++){
		r=1.0*mv;
		g=((double)(9-i)/5)*mv;
		b=0;
		this->m_rgbq30[i].rgbRed = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbGreen = g = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbBlue = b;//= RGB(r,g,b);
	}

	for (i=10; i<15; i++){
		r=((double)(14-i)/5)*mv;
		g=0;
		b=0;
		this->m_rgbq30[i].rgbRed = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbGreen = g = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbBlue = b;//= RGB(r,g,b);
	}

	for (i=15; i<20; i++){
		r=0;
		g=0;
		b=((double)(i-14)/5)*mv;
		this->m_rgbq30[i].rgbRed = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbGreen = g = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbBlue = b;//= RGB(r,g,b);
	}

	for (i=20; i<24; i++){
		r=0;
		g=((double)(i-19)/4)*mv;
		b=1.0;
		this->m_rgbq30[i].rgbRed = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbGreen = g = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbBlue = b;//= RGB(r,g,b);
	}

	for (i=24; i<29; i++){//29
		r=((double)(i-23)/5)*mv;
		g=1.0*mv;
		b=1.0*mv;
		this->m_rgbq30[i].rgbRed = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbGreen = g = r;//= RGB(r,g,b);
		this->m_rgbq30[i].rgbBlue = b;//= RGB(r,g,b);
	}
	r =1.0*mv;
	g=1.0*mv;
	b=1.0*mv;
	//this->m_ci30[29] = RGB(r,g,b);
	this->m_rgbq30[29].rgbRed = r;//= RGB(r,g,b);
	this->m_rgbq30[29].rgbGreen = g = r;//= RGB(r,g,b);
	this->m_rgbq30[29].rgbBlue = b;//= RGB(r,g,b);

	return true;
}

int CMegIndex2Color04RGBQ::initRGBQ512NP(void)
{
	for(int i=0; i < 512; i++){
		if(i <= 255){// tmp = 255;
			m_rgbq512[i] = rgbq(i,0,0);
			m_rgbq512N[i] = rgbq(0,0,i);
		}else{
			//255 + (255/2) = 255 + 126;
			if(i <= 380){
				int c = (i-255)*2;
				if(c > 255) c= 255;
				m_rgbq512[i] = rgbq(255,c,0);
				m_rgbq512N[i] = rgbq(0,c,255);
			}else{
				int c = (i - 280)*2;
				if(c > 255) c = 255;
				m_rgbq512[i] = rgbq(255,255,c);
				m_rgbq512N[i] = rgbq(c,255,255);
			}
			//TRACE(_T("i:%d color:%d \n"), i, gm_pColorIndex512[i]);
		}
	}

	return true;
}


RGBQUAD CMegIndex2Color04RGBQ::rgbq(int r, int g, int b)
{
	RGBQUAD rgbq;
	rgbq.rgbRed = r;
	rgbq.rgbGreen =g;
	rgbq.rgbBlue = b;
	rgbq.rgbReserved = 0xFF;

	return rgbq;
}
