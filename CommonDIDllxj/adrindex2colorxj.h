#pragma once
#include "ADRindex2ColorV.h"

class   AFX_EXT_CLASS CADRindex2Colorxj : public CADRindex2ColorV
{
public:
	CADRindex2Colorxj(void);
	~CADRindex2Colorxj(void);

public:
	COLORREF  m_Color768SAMH[768];
	COLORREF  m_Color768SAML[768];

	COLORREF  m_Color256SAMH[256];
	COLORREF  m_Color256SAML[256];

	COLORREF  m_Color256R[256];
	COLORREF  m_Color256B[256];
	COLORREF  m_Color256G[256];

	COLORREF  m_Color256BG[256];
	COLORREF  m_Color256BR[256];

	//continue color map;
	COLORREF  m_ColorWV256Gry[256];
	COLORREF  m_ColorWV512[512];
	COLORREF  m_ColorWV768[768];
	COLORREF  m_ColorWV1024[1024];

	//vector color scale;

};
	//if(!this->m_bInitialize){
	//	/*
	//	for(int i=0; i < 125; i++){
	//		this->m_ci255R[i] = RGB(0, 0, 125+i);
	//		//this->m_ci255G[i] = RGB(125, i, 125);
	//		//this->m_ci255B[i] = RGB(125, 125, i);
	//	}
	//	for(int i=125; i < 256; i++){//255+125=480
	//		this->m_ci255R[i] = RGB(i, 480-i, 0);
	//		//this->m_ci255G[i] = RGB(125, i, 125);
	//		//this->m_ci255B[i] = RGB(125, 125, i);
	//	}
	//	*/
	//	for(int i=0; i < 256; i++){//255+125=480
	//		//this->m_ci255R[i] = RGB(i,255 -i/2.0,0);
	//		this->m_ci255R[i] = RGB(i,255-i,0);
	//		//this->m_ci255G[i] = RGB(i, 125, 255-i); -i/2.0
	//		//this->m_ci255B[i] = RGB(125, 125, i);
	//	}

	//	for(i=0; i < 765;i++){
	//		unsigned char r =0;
	//		unsigned char g =0;
	//		unsigned char b = 0;
	//		if(i <= 255){
	//			b = 255;
	//			int c = i;
	//			if(c > 255) c = 255;
	//			g = c;
	//		}
	//		else if((i > 255) && (i <= 255*2)){
	//			g = 255;
	//			int c = i;

	//			if(c < 255) c = 255;
	//			r = c - 255;
	//		}
	//		else if(i > 255*2){
	//		/*	int c = i;

	//			if(c > 755) c = 755;
	//			r = 755 - c; 
	//			*/
	//			r =  i - 255*2;
	//			g = 255*2-i;
	//			b =255*2-i;
	//			
	//		}
	//		//if(r < 0) r = 0;if(r

	//		this->m_ci765[i]= RGB(r,g,b);
	//	}
	//	this->m_bInitialize = true;


	//	int n= 1020;//255*4;
	//	for(int i=0; i < n; i++){
	//		unsigned char r =0;
	//		unsigned char g =0;
	//		unsigned char b = 0;
	//		if(i <= 255){
	//			b = i;
	//		}
	//		else if((i > 255) && (i <= 255*2)){
	//			b = 255;
	//			g = i - 255;
	//		}
	//		else if((i > 255*2) && (i <= 255*3)){
	//			//b = 255;
	//			g = 255;
	//			r = i - 255*2;
	//		}else{// if(i <= 255*4){
	//			b = 255;
	//			//g = 255;//
	//			r = i - 255*2;
	//		}
	//		/*else if(i > 255*4){
	//		b = 255;
	//		g = 255;
	//		r = 255;
	//		}
	//		*/
	//		m_ci1020[i] = RGB(r,g,b);
	//	}

	//}