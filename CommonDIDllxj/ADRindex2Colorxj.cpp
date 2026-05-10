#include "stdafx.h"
#include "adrindex2colorxj.h"

CADRindex2Colorxj::CADRindex2Colorxj(void)
{

	//color 256 for peak show such as SAM;
	for(int c=0; c < 256; c++){
		int cc = c;
		m_Color256R[c] = cc; 
	}
	for(int c=0; c < 256; c++){
		int cc = c;
		m_Color256G[c] =  cc << 8; 
	}
	for(int c=0; c < 256; c++){
		int cc = c;
		m_Color256B[c] =  cc << 16; //blue;
	}

	//256 from Blue->green
	for(int c=0; c < 256; c++){
		int b = 255-c;//125+c; if(b > 255) b= 255;
		int g = c;
		m_Color256BG[c] =  b << 16|g<<8; 
	}
	for(int c=0; c < 256; c++){
		int b = 255-c;//+c; if(b > 255) b= 255;
		int r = c;
		m_Color256BR[c] =  b << 16|r; 
	}

	//color 512, each is for 256 for polarity display;
	for(int c=0; c < 256; c++){
		int cc = c +65;//must red;
		if(cc >= 256){
			int r = 255;
			int g = cc-125;if(g > 255) g = 255;
			m_Color256SAMH[c] = g << 8|r;//don't switch;
		}else{
			m_Color256SAMH[c] = cc;
		}
	}
	for(int c=0; c < 256; c++){
		int cc = c + 65;//must blue;
		if(cc > 255){
			int b = 255;
			int g = cc-125;if(g > 255) g=255;
			m_Color256SAML[c] = b << 16|g << 8;//don't switch;
		}else{
			m_Color256SAML[c] = cc << 16;
		}
	}

	//768 color hot;
	for(int c=0; c < 768; c++){
		int i= c +  65;
		if(i > 512){
			int b = i - 512; if(b > 255) b=255;
			m_Color768SAMH[c] = b << 16|255 << 8|255;
		}else if(i > 256){
			int g = i - 255; if(g > 255) g = 255;
			m_Color768SAMH[c] =  g << 8|255;
		}else{
			if(i > 255) i = 255;
			m_Color768SAMH[c] =  i;
		}
	}
	//low color;
	for(int c=0; c < 768; c++){
		int i= c +  65;
		if(i > 512){
			int g = i - 512; if(g > 255) g=255;
			m_Color768SAML[c] = 255 << 16|g << 8|255;
		}else if(i > 256){
			int g = i - 255; if(g > 255) g=255;
			m_Color768SAML[c] =  255 << 16|g << 8;
		}else{
			if(i > 255) i = 255;
			m_Color768SAML[c] =  i < 16;
		}
	}

	//continue color map
	//gray scale;
	for(int c=0; c < 256; c++){
		BYTE cc = c;
		m_ColorWV256Gry[c] = RGB(cc,cc,cc);//gray scale;
	}
	//color 512;
	for(int c=0; c < 512; c++){
		if(c < 255){
			m_ColorWV512[c] = RGB(c,0,255-c);//0xFF000000| c << 16; 
		}else{
			//int r = 255;
			int g = c - 255;
			m_ColorWV512[c] = RGB(255,g,0);//0xFF000000| r << 16 | b << 8;//
		}
	}
	//color 768
	for(int c=0; c < 768; c++){
		if(c < 255){
			int g=c;
			this->m_ColorWV768[c] = RGB(0,g,255);// 0xFF000000| c << 16; 
		}else if(c < 512){
			int r = c - 255;
			this->m_ColorWV768[c] = RGB(r,255,0);// 0xFF000000| r << 16 | b << 8;//
		}else{
			int b = c - 512;
			this->m_ColorWV768[c] = RGB(255,0,b);//0xFF000000| rb << 16 | rb << 8 | g;
		}
	}
	//color 1024
	for(int c=0; c < 1024; c++){
		if(c < 255){
			int b=c;
			this->m_ColorWV1024[c] = RGB(0,0,b);//0xFF000000| c << 8; //| tmp << 8 |tmp;
		}else if(c < 512){
			int g = c - 255;
			this->m_ColorWV1024[c] = RGB(0,g,255);//0xFF000000| b << 8|g;
		}else if(c < 768){
			int r = c - 512;
			if(r >255) r=255;
			this->m_ColorWV1024[c] = RGB(r,255,0);//0xFF000000|r << 16 | b << 8;
		}else{
			int b = c - 768;
			if(b > 255) b=255;
			this->m_ColorWV1024[c] = RGB(255,0,b);//0xFF000000|r << 16 | r << 8 | b;
		}
	}

}

CADRindex2Colorxj::~CADRindex2Colorxj(void)
{
}
