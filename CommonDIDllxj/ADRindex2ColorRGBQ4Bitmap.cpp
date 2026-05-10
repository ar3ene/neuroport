#include "stdafx.h"
#include "ADRindex2ColorRGBQ4Bitmap.h"

 #define RGBQX(r,g,b,rgbq)      

CADRindex2ColorRGBQ4Bitmap::CADRindex2ColorRGBQ4Bitmap(void)
{
	//256 WITH marks
	const BYTE mkMax = 0xF;//max number of marks;
	const BYTE mkMin = 0x0;//min number of marks;
	m_ppRGBQ256M = (RGBQUAD **)::malloc(sizeof(RGBQUAD *)*(mkMax));
	ASSERT(m_ppRGBQ256M);
	for(int mk=mkMin; mk < mkMax; mk++){
		m_ppRGBQ256M[mk] = (RGBQUAD *)::malloc(256*sizeof(RGBQUAD));
		ASSERT(m_ppRGBQ256M[mk]);
		for(int c=0; c < 256; c++){
			BYTE cc = c;
			switch(mk){
				case 0:								 
					m_ppRGBQ256M[mk][c] = this->setColorRgbq(c,c,c);//(c,c,c);//0xFF000000| c << 16 | c << 8 |c;//#define RGB(r,g,b) ((RGBQUAD)(((BYTE)(r)|((WORD)((BYTE)(g))<<8))|(((DWORD)(BYTE)(b))<<16)))
 					break;
				case 1:
					m_ppRGBQ256M[mk][c] = this->setColorRgbq(c,0,0);// 0xFF000000|c << 16;//RGB(cc,0,0);
					break;
				case 2:
					m_ppRGBQ256M[mk][c] = this->setColorRgbq(0,0,c);//0xFF000000|c;//RGB(0,0,cc);
					break;
				case 3:
					m_ppRGBQ256M[mk][c] = this->setColorRgbq(0,c,0);//0xFF000000|c << 8;//RGB(0,cc,0); 
					break;
				case 4:
					m_ppRGBQ256M[mk][c] = this->setColorRgbq(c,c/2,0);//0xFF000000|c << 16| c << 8;//RGB(cc, cc,0);
					break;
				default:
					m_ppRGBQ256M[mk][c] = this->setColorRgbq(c,c,c);//0xFF000000| c << 16 | c << 8 |c;//RGB(cc,cc,cc);
			}//switch end;
		}//color end
	}//mark end;

	for(int c=0; c < 256; c++){
		BYTE cc = c;
		m_rgbq256[c] = this->setColorRgbq(c,c,c);//RGB(cc,cc,cc);//gray scale;
	}
	for(int c=0; c < 256; c++){
		//int cc = c+125; if(cc > 255) cc = 255;
		int r = 255-c*10; if(r < 0) r = 0; if(r > 255) r = 255;
		int g = c*10 + 125; if(g < 0) g = 0; if(g > 255) g = 255;
		int b = c*10 ; if(c < 0) c = 0; if(c > 255) c = 255;
		m_rgbq256RF[c] = this->setColorRgbq(r,g,b);// 0xFF000000|b<<16| g<<8|r;
	}

	//color 512;
	for(int c=0; c < 512; c++){
		if(c < 255){
			m_rgbq512[c] = this->setColorRgbq(c,0,0);//0xFF000000| c << 16; 
		}else{
			int r = 255;
			int b = c - 255;
			m_rgbq512[c] = this->setColorRgbq(r,0,b);// 0xFF000000| r << 16 | b << 8;//
		}
	}
	//color 768
	for(int c=0; c < 768; c++){
		if(c < 255){
			this->m_rgbq768[c] = this->setColorRgbq(0,0,c);// 0xFF000000| c << 16; 
		}else if(c < 512){
			int r = 255;
			int b = c - 255;
			this->m_rgbq768[c] = this->setColorRgbq(r,0,b);//0xFF000000| r << 16 | b << 8;//
		}else{
			int rb = 255;
			int g = c - 512;
			this->m_rgbq768[c] = this->setColorRgbq(rb,g,rb);//0xFF000000| rb << 16 | rb << 8 | g;
		}
	}
	//color 1024
	for(int c=0; c < 1024; c++){
		if(c < 255){
			this->m_rgbq1024[c] = this->setColorRgbq(0,0,c);// 0xFF000000| c << 8; //| tmp << 8 |tmp;
		}else if(c < 512){
			int b = 255;
			int g = c - 255;
			this->m_rgbq1024[c] = this->setColorRgbq(0,g,b);//0xFF000000| b << 8|g;
		}else if(c < 768){
			int r = 255;
			int b = c - 512;
			this->m_rgbq1024[c] = this->setColorRgbq(r,0,b);//0xFF000000|r << 16 | b << 8;
		}else{
			int r = 255;
			int b = c - 768;
			this->m_rgbq1024[c] = this->setColorRgbq(r,r,b);//0xFF000000|r << 16 | r << 8 | b;
		}
	}

}


CADRindex2ColorRGBQ4Bitmap::~CADRindex2ColorRGBQ4Bitmap(void)
{
 	for(int mk=0; mk < 0xF; mk++){
		if(m_ppRGBQ256M[mk])::free(m_ppRGBQ256M[mk]);
	}
	free(this->m_ppRGBQ256M);
	this->m_ppRGBQ256M = NULL;

}


RGBQUAD CADRindex2ColorRGBQ4Bitmap::setColorRgbq(int r, int g, int b)
{
	RGBQUAD rgbq;
	rgbq.rgbRed = r;
	rgbq.rgbGreen =g;
	rgbq.rgbBlue = b;
	rgbq.rgbReserved = 0xFF;

	return rgbq;
}
