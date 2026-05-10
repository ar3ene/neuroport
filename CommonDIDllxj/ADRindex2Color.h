#pragma once
#include "definesmacromedix.h"
 
//show mode;
#define SPCTM_SHOW1C_NORMAL           0 //showing select line;
#define SPCTM_SHOW1C_MOVE_SPCTM       1 //MOVE THE SPECTRUM
#define SPCTM_SHOW1C_MOVE_WAVE        2 //MOVE THE SINGLE WAVE

#define SPCTM_SHOWCNTMAP_NORMAL           0 //showing select line;
#define SPCTM_SHOWCNTMAP_MOVE_SPCTM       1 //MOVE THE SPECTRUM
#define SPCTM_SHOWCNTMAP_SWICH_SNS_SELECT 2 //MOVE THE SPECTRUM
#define SPCTM_SHOWCNTMAP_SWICH_SNS_SHOW   3 //MOVE THE SPECTRUM
#define SPCTM_SHOWCNTMAP_PICK_CXC_CNT     4 //MOVE THE SPECTRUM



//#define SPCTM_SCRLSCAL 255
#define SPCTM_SCRLSCAL 1024
#define SPCTM_SCRLPAGE 10
#define SPCTM_WND_MAX  12  //3X9
#define SPCTM_VIEW_TRL_MRG  0.05 
#define SPCTM_MIN_RANG             0.0000001

//View mode for showing data in a way for best presentation;
#define SPCTM_VIEW_WNDW_STD        0  //Window view with all range  (exrama or maxima are shown as extra)
#define SPCTM_VIEW_WNDW_CUTX       1  //window view with limit range(exrama or maxima are shown as mean or zero) 
#define SPCTM_VIEW_PEAK_BSL0       2  //Peak view based on zero baseline;
#define SPCTM_VIEW_PEAK_BSLM       3  //Peak view based on zero baseline;

//setting control message;
#define SPCTM_SHOW_DLG_SETTINGS    1
#define SPCTM_SHOW_UPDATE_VIEWERS  2
#define SPCTM_CTLSET_VIEWCLASSGRP  3
#define SPCTM_CTLSET_VIEWDATATYP   4
#define SPCTM_SELECT_ONE2CNTMAP    5




class  AFX_EXT_CLASS CADRindex2Color
{
public:
	CADRindex2Color(void);
	~CADRindex2Color(void);

public:
	//with Marks for MSL
	COLORREF** m_ppColor256M;//BITMAPINFO->RGBQUAD (0xFFrrggbb); //
	//RGBQUAD** m_ppColor256M;  
	////green->red;
	COLORREF  m_Color256RF[256];
	//gray scale;
	COLORREF  m_Color256[256];
	//continue color map;
	COLORREF  m_Color512[512];
	COLORREF  m_Color768[768];
	COLORREF  m_Color1024[1024];

	COLORREF  m_cmnColor143[144];
	CString   m_cmnClrName143[144];

	//peak color mapping

	COLORREF getCommonColor(int i);
};
	//m_ppColor256M = (RGBQUAD **)::malloc(sizeof(RGBQUAD *)*(mkMax));
	//ASSERT(m_ppColor256M);
	//for(int mk=mkMin; mk < mkMax; mk++){
	//	m_ppColor256M[mk] = (RGBQUAD *)::malloc(256*sizeof(COLORREF));
	//	ASSERT(m_ppColor256M[mk]);
	//	for(int c=0; c < 256; c++){
	//		BYTE cc = c;
	//		switch(mk){
	//			case 0:
	//			    m_ppColor256M[mk][c] =  0xFF000000| c << 16 | c << 8 |c;//RGB(cc,cc,cc);
	//				break;
	//			case 1:
	//				m_ppColor256M[mk][c] = 0xFF000000|c << 16;//RGB(cc,0,0);
	//				break;
	//			case 2:
	//				m_ppColor256M[mk][c] = 0xFF000000|c;//RGB(0,0,cc);
	//				break;
	//			case 3:
	//				m_ppColor256M[mk][c] = 0xFF000000|c << 8;//RGB(0,cc,0); 
	//				break;
	//			case 4:
	//				m_ppColor256M[mk][c] = 0xFF000000|c << 16| c << 8;//RGB(cc, cc,0);
	//				break;
	//			default:
	//			    m_ppColor256M[mk][c] = 0xFF000000| c << 16 | c << 8 |c;//RGB(cc,cc,cc);
	//		}//switch end;
	//	}//color end
	//}//mark end;
	//gray scale;