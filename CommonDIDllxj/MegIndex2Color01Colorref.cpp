#include "stdafx.h"
#include "MegIndex2Color01Colorref.h"


CMegIndex2Color01Colorref::CMegIndex2Color01Colorref(void)
{
	for(int i=0; i<255;i++){
		this->m_ci255[i] = CMegIndex2Color01Colorref::indexRange255Gray(i);
	}
	for(int i=0; i<765;i++){
		this->m_ci765[i] = CMegIndex2Color01Colorref::indexRange765(i);
	}
	for(int i=0; i<1020;i++){
		this->m_ci1020[i] = CMegIndex2Color01Colorref::indexRange1020(i);
	}
	m_ci3[0] = RGB(0,0,0);
	m_ci3[0] = RGB(90,90,90);
	m_ci3[0] = RGB(255,255,255);

	this->m_i2gL3[0]=RGB(30,30,30);
	this->m_i2gL3[1]=RGB(60,60,60);
	this->m_i2gL3[2]=RGB(90,90,90);

	this->m_i2gH3[0]=RGB(130,130,130);
	this->m_i2gH3[1]=RGB(160,160,160);
	this->m_i2gH3[2]=RGB(190,190,190);
	
	this->init512NP();
	this->initCtfColor30();


}
 
CMegIndex2Color01Colorref::~CMegIndex2Color01Colorref(void)
{
}

COLORREF CMegIndex2Color01Colorref::indexRange1020(const int iColor)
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

	return RGB(r,g,b);
}

COLORREF CMegIndex2Color01Colorref::indexRange765(const int iColor)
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
	return RGB(r,g,b);
}

COLORREF CMegIndex2Color01Colorref::indexRange255Gray(const int iColor)
{
	unsigned char r = iColor;
	unsigned char g = iColor;
	unsigned char b = iColor;

	return RGB(r,g,b);
}

int CMegIndex2Color01Colorref::initCtfColor30(void)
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
		this->m_ci30[i] = RGB(r,g,b);
	}

	for (i=5; i<10; i++){
		r=1.0*mv;
		g=((double)(9-i)/5)*mv;
		b=0;
		this->m_ci30[i] = RGB(r,g,b);
	}

	for (i=10; i<15; i++){
		r=((double)(14-i)/5)*mv;
		g=0;
		b=0;
		this->m_ci30[i] = RGB(r,g,b);
	}

	for (i=15; i<20; i++){
		r=0;
		g=0;
		b=((double)(i-14)/5)*mv;
		this->m_ci30[i] = RGB(r,g,b);
	}

	for (i=20; i<24; i++){
		r=0;
		g=((double)(i-19)/4)*mv;
		b=1.0;
		this->m_ci30[i] = RGB(r,g,b);
	}

	for (i=24; i<29; i++){//29
		r=((double)(i-23)/5)*mv;
		g=1.0*mv;
		b=1.0*mv;
		this->m_ci30[i] = RGB(r,g,b);
	}
	r =1.0*mv;
	g=1.0*mv;
	b=1.0*mv;
	this->m_ci30[29] = RGB(r,g,b);

	return true;
}

int CMegIndex2Color01Colorref::init512NP(void)
{
	for(int i=0; i < 512; i++){
		if(i <= 255){// tmp = 255;
			m_i2c512[i] = RGB(i,0,0);
			m_i2c512N[i] = RGB(0,0,i);
		}else{
			//255 + (255/2) = 255 + 126;
			if(i <= 380){
				int c = (i-255)*2;
				if(c > 255) c= 255;
				m_i2c512[i] = RGB(255,c,0);
				m_i2c512N[i] = RGB(0,c,255);
			}else{
				int c = (i - 280)*2;
				if(c > 255) c = 255;
				m_i2c512[i] = RGB(255,255,c);
				m_i2c512N[i] = RGB(c,255,255);
			}
			//TRACE(_T("i:%d color:%d \n"), i, gm_pColorIndex512[i]);
		}
	}

	return true;
}
