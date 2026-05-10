#include "StdAfx.h"
#include "adrindex2color.h"
	
//static COLORREF** CADRindex2Color:: = NULL;
struct NAME_COLORX{
	CString name;
	COLORREF color;
}name_colorx;
const COLORREF colAliceBlue = RGB(240, 248, 255);
const COLORREF colAntiqueWhite = RGB(250, 235, 215);
const COLORREF colAqua = RGB(0, 255, 255);
const COLORREF colAquamarine = RGB(127, 255, 212);
const COLORREF colAzure = RGB(240, 255, 255);
const COLORREF colBeige = RGB(245, 245, 220);
const COLORREF colBisque = RGB(255, 228, 196);
const COLORREF colBlack = RGB(0, 0, 0);
const COLORREF colBlanchedAlmond = RGB(255, 255, 205);
const COLORREF colBlue = RGB(0, 0, 255);
const COLORREF colBlueViolet = RGB(138, 43, 226);
const COLORREF colBrown = RGB(165, 42, 42);
const COLORREF colBurlywood = RGB(222, 184, 135);
const COLORREF colCadetBlue = RGB(95, 158, 160);
const COLORREF colChartreuse = RGB(127, 255, 0);
const COLORREF colChocolate = RGB(210, 105, 30);
const COLORREF colCoral = RGB(255, 127, 80);
const COLORREF colCornflowerBlue = RGB(100, 149, 237);
const COLORREF colCornsilk = RGB(255, 248, 220);
const COLORREF colCrimson = RGB(220, 20, 60);
const COLORREF colCyan = RGB(0, 255, 255);
const COLORREF colDarkBlue = RGB(0, 0, 139);
const COLORREF colDarkCyan = RGB(0, 139, 139);
const COLORREF colDarkGoldenRod = RGB(184, 134, 11);
const COLORREF colDarkGray = RGB(169, 169, 169);
const COLORREF colDarkGreen = RGB(0, 100, 0);
const COLORREF colDarkKhaki = RGB(189, 183, 107);
const COLORREF colDarkMagenta = RGB(139, 0, 139);
const COLORREF colDarkOliveGreen = RGB(85, 107, 47);
const COLORREF colDarkOrange = RGB(255, 140, 0);
const COLORREF colDarkOrchid = RGB(153, 50, 204);
const COLORREF colDarkRed = RGB(139, 0, 0);
const COLORREF colDarkSalmon = RGB(233, 150, 122);
const COLORREF colDarkSeaGreen = RGB(143, 188, 143);
const COLORREF colDarkSlateBlue = RGB(72, 61, 139);
const COLORREF colDarkSlateGray = RGB(47, 79, 79);
const COLORREF colDarkTurquoise = RGB(0, 206, 209);
const COLORREF colDarkViolet = RGB(148, 0, 211);
const COLORREF colDeepPink = RGB(255, 20, 147);
const COLORREF colDeepSkyBlue = RGB(0, 191, 255);
const COLORREF colDimGray = RGB(105, 105, 105);
const COLORREF colDodgerBlue = RGB(30, 144, 255);
const COLORREF colFireBrick = RGB(178, 34, 34);
const COLORREF colFloralWhite = RGB(255, 250, 240);
const COLORREF colForestGreen = RGB(34, 139, 34);
const COLORREF colFuchsia = RGB(255, 0, 255);
const COLORREF colGainsboro = RGB(220, 220, 220);
const COLORREF colGhostWhite = RGB(248, 248, 255);
const COLORREF colGold = RGB(255, 215, 0);
const COLORREF colGoldenRod = RGB(218, 165, 32);
const COLORREF colGray = RGB(127, 127, 127);
const COLORREF colGreen = RGB(0, 128, 0);
const COLORREF colGreenYellow = RGB(173, 255, 47);
const COLORREF colHoneyDew = RGB(240, 255, 240);
const COLORREF colHotPink = RGB(255, 105, 180);
const COLORREF colIndianRed = RGB(205, 92, 92);
const COLORREF colIndigo = RGB(75, 0, 130);
const COLORREF colIvory = RGB(255, 255, 240);
const COLORREF colKhaki = RGB(240, 230, 140);
const COLORREF colLavender = RGB(230, 230, 250);
const COLORREF colLavenderBlush = RGB(255, 240, 245);
const COLORREF colLawngreen = RGB(124, 252, 0);
const COLORREF colLemonChiffon = RGB(255, 250, 205);
const COLORREF colLightBlue = RGB(173, 216, 230);
const COLORREF colLightCoral = RGB(240, 128, 128);
const COLORREF colLightCyan = RGB(224, 255, 255);
const COLORREF colLightGoldenRodYellow = RGB(250, 250, 210);
const COLORREF colLightGreen = RGB(144, 238, 144);
const COLORREF colLightGrey = RGB(211, 211, 211);
const COLORREF colLightPink = RGB(255, 182, 193);
const COLORREF colLightSalmon = RGB(255, 160, 122);
const COLORREF colLightSeaGreen = RGB(32, 178, 170);
const COLORREF colLightSkyBlue = RGB(135, 206, 250);
const COLORREF colLightSlateGray = RGB(119, 136, 153);
const COLORREF colLightSteelBlue = RGB(176, 196, 222);
const COLORREF colLightYellow = RGB(255, 255, 224);
const COLORREF colLime = RGB(0, 255, 0);
const COLORREF colLimeGreen = RGB(50, 205, 50);
const COLORREF colLinen = RGB(250, 240, 230);
const COLORREF colMagenta = RGB(255, 0, 255);
const COLORREF colMaroon = RGB(128, 0, 0);
const COLORREF colMediumAquamarine = RGB(102, 205, 170);
const COLORREF colMediumBlue = RGB(0, 0, 205);
const COLORREF colMediumOrchid = RGB(186, 85, 211);
const COLORREF colMediumPurple = RGB(147, 112, 219);
const COLORREF colMediumSeaGreen = RGB(60, 179, 113);
const COLORREF colMediumSlateBlue = RGB(123, 104, 238);
const COLORREF colMediumSpringGreen = RGB(0, 250, 154);
const COLORREF colMediumTurquoise = RGB(72, 209, 204);
const COLORREF colMediumVioletRed = RGB(199, 21, 133);
const COLORREF colMidnightBlue = RGB(25, 25, 112);
const COLORREF colMintCream = RGB(245, 255, 250);
const COLORREF colMistyRose = RGB(255, 228, 225);
const COLORREF colMoccasin = RGB(255, 228, 181);
const COLORREF colNavajoWhite = RGB(255, 222, 173);
const COLORREF colNavy = RGB(0, 0, 128);
const COLORREF colNavyblue = RGB(159, 175, 223);
const COLORREF colOldLace = RGB(253, 245, 230);
const COLORREF colOlive = RGB(128, 128, 0);
const COLORREF colOliveDrab = RGB(107, 142, 35);
const COLORREF colOrange = RGB(255, 165, 0);
const COLORREF colOrangeRed = RGB(255, 69, 0);
const COLORREF colOrchid = RGB(218, 112, 214);
const COLORREF colPaleGoldenRod = RGB(238, 232, 170);
const COLORREF colPaleGreen = RGB(152, 251, 152);
const COLORREF colPaleTurquoise = RGB(175, 238, 238);
const COLORREF colPaleVioletRed = RGB(219, 112, 147);
const COLORREF colPapayaWhip = RGB(255, 239, 213);
const COLORREF colPeachPuff = RGB(255, 218, 185);
const COLORREF colPeru = RGB(205, 133, 63);
const COLORREF colPink = RGB(255, 192, 203);
const COLORREF colPlum = RGB(221, 160, 221);
const COLORREF colPowderBlue = RGB(176, 224, 230);
const COLORREF colPurple = RGB(128, 0, 128);
const COLORREF colRed = RGB(255, 0, 0);
const COLORREF colRosyBrown = RGB(188, 143, 143);
const COLORREF colRoyalBlue = RGB(65, 105, 225);
const COLORREF colSaddleBrown = RGB(139, 69, 19);
const COLORREF colSalmon = RGB(250, 128, 114);
const COLORREF colSandyBrown = RGB(244, 164, 96);
const COLORREF colSeaGreen = RGB(46, 139, 87);
const COLORREF colSeaShell = RGB(255, 245, 238);
const COLORREF colSienna = RGB(160, 82, 45);
const COLORREF colSilver = RGB(192, 192, 192);
const COLORREF colSkyBlue = RGB(135, 206, 235);
const COLORREF colSlateBlue = RGB(106, 90, 205);
const COLORREF colSlateGray = RGB(112, 128, 144);
const COLORREF colSnow = RGB(255, 250, 250);
const COLORREF colSpringGreen = RGB(0, 255, 127);
const COLORREF colSteelBlue = RGB(70, 130, 180);
const COLORREF colTan = RGB(210, 180, 140);
const COLORREF colTeal = RGB(0, 128, 128);
const COLORREF colThistle = RGB(216, 191, 216);
const COLORREF colTomato = RGB(255, 99, 71);
const COLORREF colTurquoise = RGB(64, 224, 208);
const COLORREF colViolet = RGB(238, 130, 238);
const COLORREF colWheat = RGB(245, 222, 179);
const COLORREF colWhite = RGB(255, 255, 255);
const COLORREF colWhiteSmoke = RGB(245, 245, 245);
const COLORREF colYellow = RGB(255, 255, 0);
const COLORREF colYellowGreen = RGB(139, 205, 50);


CADRindex2Color::CADRindex2Color(void)
:m_ppColor256M(NULL)
{
	/*
COLORREF
The COLORREF value is used to specify an RGB color. 

typedef DWORD COLORREF;
typedef DWORD *LPCOLORREF;
Remarks
When specifying an explicit RGB color, the COLORREF value 
has the following hexadecimal form: 

0x00bbggrr 
The low-order byte contains a value for the relative 
intensity of red; the second byte contains a value for green; 
and the third byte contains a value for blue. The high-order 
byte must be zero. The maximum value for a single byte is 0xFF (0-255). 

To create a COLORREF color value, use the RGB macro. 
To extract the individual values for the red, green, 
and blue components of a color value, use the GetRValue, 
GetGValue, and GetBValue macros, respectively. 

2011-2-29
RGBQUAD:
0xFFrrggbb;
*/

	//256 WITH marks
	const int mkMax = 0xF;//max number of marks;
	const int mkMin = 0x0;//min number of marks;
	m_ppColor256M = (COLORREF **)::malloc(sizeof(COLORREF *)*(mkMax));
	ASSERT(m_ppColor256M);
	for(int mk=mkMin; mk < mkMax; mk++){
		m_ppColor256M[mk] = (COLORREF *)::malloc(256*sizeof(COLORREF));
		ASSERT(m_ppColor256M[mk]);
		for(int c=0; c < 256; c++){
			BYTE cc = c;
			switch(mk){
				case 0:
				    m_ppColor256M[mk][c] =  0xFF000000| c << 16 | c << 8 |c;//#define RGB(r,g,b) ((COLORREF)(((BYTE)(r)|((WORD)((BYTE)(g))<<8))|(((DWORD)(BYTE)(b))<<16)))

					break;
				case 1:
					m_ppColor256M[mk][c] = 0xFF000000|c << 16;//RGB(cc,0,0);
					break;
				case 2:
					m_ppColor256M[mk][c] = 0xFF000000|c;//RGB(0,0,cc);
					break;
				case 3:
					m_ppColor256M[mk][c] = 0xFF000000|c << 8;//RGB(0,cc,0); 
					break;
				case 4:
					m_ppColor256M[mk][c] = 0xFF000000|c << 16| c << 8;//RGB(cc, cc,0);
					break;
				default:
				    m_ppColor256M[mk][c] = 0xFF000000| c << 16 | c << 8 |c;//RGB(cc,cc,cc);
			}//switch end;
		}//color end
	}//mark end;

	for(int c=0; c < 256; c++){
		BYTE cc = c;
		m_Color256[c] = RGB(cc,cc,cc);//gray scale;
	}
	for(int c=0; c < 256; c++){
		//int cc = c+125; if(cc > 255) cc = 255;
		int r = 255-c*10; if(r < 0) r = 0; if(r > 255) r = 255;
		int g = c*10 + 125; if(g < 0) g = 0; if(g > 255) g = 255;
		int b = c*10 ; if(c < 0) c = 0; if(c > 255) c = 255;
		m_Color256RF[c] = 0xFF000000|b<<16| g<<8|r;
	}

	//color 512;
	for(int c=0; c < 512; c++){
		if(c < 255){
			m_Color512[c] = 0xFF000000| c << 16; 
		}else{
			int r = 255;
			int b = c - 255;
			m_Color512[c] = 0xFF000000| r << 16 | b << 8;//
		}
	}
	//color 768
	for(int c=0; c < 768; c++){
		if(c < 255){
			this->m_Color768[c] = 0xFF000000| c << 16; 
		}else if(c < 512){
			int r = 255;
			int b = c - 255;
			this->m_Color768[c] = 0xFF000000| r << 16 | b << 8;//
		}else{
			int rb = 255;
			int g = c - 512;
			this->m_Color768[c] = 0xFF000000| rb << 16 | rb << 8 | g;
		}
	}
	//color 1024
	for(int c=0; c < 1024; c++){
		if(c < 255){
			this->m_Color1024[c] = 0xFF000000| c << 8; //| tmp << 8 |tmp;
		}else if(c < 512){
			int b = 255;
			int g = c - 255;
			this->m_Color1024[c] = 0xFF000000| b << 8|g;
		}else if(c < 768){
			int r = 255;
			int b = c - 512;
			this->m_Color1024[c] = 0xFF000000|r << 16 | b << 8;
		}else{
			int r = 255;
			int b = c - 768;
			this->m_Color1024[c] = 0xFF000000|r << 16 | r << 8 | b;
		}
	}

	//
	m_cmnColor143[0] = RGB(255, 0, 0);
	m_cmnColor143[1] = RGB(0, 255, 0);
	m_cmnColor143[2] = RGB(0, 0, 255);
	m_cmnColor143[3] = RGB(127, 255, 212);
	m_cmnColor143[4] = RGB(240, 255, 255);
	m_cmnColor143[5] = RGB(245, 245, 220);
	m_cmnColor143[6] = RGB(255, 228, 196);
	m_cmnColor143[7] = RGB(25, 25, 25);	 //0,0,0
	m_cmnColor143[8] = RGB(255, 255, 205);
	m_cmnColor143[9] = RGB(25, 25, 255);	 ////  0,0,255
	m_cmnColor143[10] = RGB(138, 43, 226);
	m_cmnColor143[11] = RGB(165, 42, 42);
	m_cmnColor143[12] = RGB(222, 184, 135);
	m_cmnColor143[13] = RGB(95, 158, 160);
	m_cmnColor143[14] = RGB(127, 255, 0);
	m_cmnColor143[15] = RGB(210, 105, 30);
	m_cmnColor143[16] = RGB(255, 127, 80);
	m_cmnColor143[17] = RGB(100, 149, 237);
	m_cmnColor143[18] = RGB(255, 248, 220);
	m_cmnColor143[19] = RGB(220, 20, 60);
	m_cmnColor143[20] = RGB(0, 255, 255);
	m_cmnColor143[21] = RGB(0, 0, 139);
	m_cmnColor143[22] = RGB(0, 139, 139);
	m_cmnColor143[23] = RGB(184, 134, 11);
	m_cmnColor143[24] = RGB(169, 169, 169);
	m_cmnColor143[25] = RGB(0, 100, 0);
	m_cmnColor143[26] = RGB(189, 183, 107);
	m_cmnColor143[27] = RGB(139, 0, 139);
	m_cmnColor143[28] = RGB(85, 107, 47);
	m_cmnColor143[29] = RGB(255, 140, 0);
	m_cmnColor143[30] = RGB(153, 50, 204);
	m_cmnColor143[31] = RGB(139, 0, 0);
	m_cmnColor143[32] = RGB(233, 150, 122);
	m_cmnColor143[33] = RGB(143, 188, 143);
	m_cmnColor143[34] = RGB(72, 61, 139);
	m_cmnColor143[35] = RGB(47, 79, 79);
	m_cmnColor143[36] = RGB(0, 206, 209);
	m_cmnColor143[37] = RGB(148, 0, 211);
	m_cmnColor143[38] = RGB(255, 20, 147);
	m_cmnColor143[39] = RGB(0, 191, 255);
	m_cmnColor143[40] = RGB(105, 105, 105);
	m_cmnColor143[41] = RGB(30, 144, 255);
	m_cmnColor143[42] = RGB(178, 34, 34);
	m_cmnColor143[43] = RGB(255, 250, 240);
	m_cmnColor143[44] = RGB(34, 139, 34);
	m_cmnColor143[45] = RGB(255, 0, 255);
	m_cmnColor143[46] = RGB(220, 220, 220);
	m_cmnColor143[47] = RGB(248, 248, 255);
	m_cmnColor143[48] = RGB(255, 215, 0);
	m_cmnColor143[49] = RGB(218, 165, 32);
	m_cmnColor143[50] = RGB(127, 127, 127);
	m_cmnColor143[51] = RGB(0, 128, 0);
	m_cmnColor143[52] = RGB(173, 255, 47);
	m_cmnColor143[53] = RGB(240, 255, 240);
	m_cmnColor143[54] = RGB(255, 105, 180);
	m_cmnColor143[55] = RGB(205, 92, 92);
	m_cmnColor143[56] = RGB(75, 0, 130);
	m_cmnColor143[57] = RGB(255, 255, 240);
	m_cmnColor143[58] = RGB(240, 230, 140);
	m_cmnColor143[59] = RGB(230, 230, 250);
	m_cmnColor143[60] = RGB(255, 240, 245);
	m_cmnColor143[61] = RGB(124, 252, 0);
	m_cmnColor143[62] = RGB(255, 250, 205);
	m_cmnColor143[63] = RGB(173, 216, 230);
	m_cmnColor143[64] = RGB(240, 128, 128);
	m_cmnColor143[65] = RGB(224, 255, 255);
	m_cmnColor143[66] = RGB(250, 250, 210);
	m_cmnColor143[67] = RGB(144, 238, 144);
	m_cmnColor143[68] = RGB(211, 211, 211);
	m_cmnColor143[69] = RGB(255, 182, 193);
	m_cmnColor143[70] = RGB(255, 160, 122);
	m_cmnColor143[71] = RGB(32, 178, 170);
	m_cmnColor143[72] = RGB(135, 206, 250);
	m_cmnColor143[73] = RGB(119, 136, 153);
	m_cmnColor143[74] = RGB(176, 196, 222);
	m_cmnColor143[75] = RGB(255, 255, 224);
	m_cmnColor143[76] = RGB(0, 255, 0);
	m_cmnColor143[77] = RGB(50, 205, 50);
	m_cmnColor143[78] = RGB(250, 240, 230);
	m_cmnColor143[79] = RGB(255, 0, 255);
	m_cmnColor143[80] = RGB(128, 0, 0);
	m_cmnColor143[81] = RGB(102, 205, 170);
	m_cmnColor143[82] = RGB(0, 0, 205);
	m_cmnColor143[83] = RGB(186, 85, 211);
	m_cmnColor143[84] = RGB(147, 112, 219);
	m_cmnColor143[85] = RGB(60, 179, 113);
	m_cmnColor143[86] = RGB(123, 104, 238);
	m_cmnColor143[87] = RGB(0, 250, 154);
	m_cmnColor143[88] = RGB(72, 209, 204);
	m_cmnColor143[89] = RGB(199, 21, 133);
	m_cmnColor143[90] = RGB(25, 25, 112);
	m_cmnColor143[91] = RGB(245, 255, 250);
	m_cmnColor143[92] = RGB(255, 228, 225);
	m_cmnColor143[93] = RGB(255, 228, 181);
	m_cmnColor143[94] = RGB(255, 222, 173);
	m_cmnColor143[95] = RGB(0, 0, 128);
	m_cmnColor143[96] = RGB(159, 175, 223);
	m_cmnColor143[97] = RGB(253, 245, 230);
	m_cmnColor143[98] = RGB(128, 128, 0);
	m_cmnColor143[99] = RGB(107, 142, 35);
	m_cmnColor143[100] = RGB(255, 165, 0);
	m_cmnColor143[101] = RGB(255, 69, 0);
	m_cmnColor143[102] = RGB(218, 112, 214);
	m_cmnColor143[103] = RGB(238, 232, 170);
	m_cmnColor143[104] = RGB(152, 251, 152);
	m_cmnColor143[105] = RGB(175, 238, 238);
	m_cmnColor143[106] = RGB(219, 112, 147);
	m_cmnColor143[107] = RGB(255, 239, 213);
	m_cmnColor143[108] = RGB(255, 218, 185);
	m_cmnColor143[109] = RGB(205, 133, 63);
	m_cmnColor143[110] = RGB(255, 192, 203);
	m_cmnColor143[111] = RGB(221, 160, 221);
	m_cmnColor143[112] = RGB(176, 224, 230);
	m_cmnColor143[113] = RGB(128, 0, 128);
	m_cmnColor143[114] = RGB(255, 0, 0);
	m_cmnColor143[115] = RGB(188, 143, 143);
	m_cmnColor143[116] = RGB(65, 105, 225);
	m_cmnColor143[117] = RGB(139, 69, 19);
	m_cmnColor143[118] = RGB(250, 128, 114);
	m_cmnColor143[119] = RGB(244, 164, 96);
	m_cmnColor143[120] = RGB(46, 139, 87);
	m_cmnColor143[121] = RGB(255, 245, 238);
	m_cmnColor143[122] = RGB(160, 82, 45);
	m_cmnColor143[123] = RGB(192, 192, 192);
	m_cmnColor143[124] = RGB(135, 206, 235);
	m_cmnColor143[125] = RGB(106, 90, 205);
	m_cmnColor143[126] = RGB(112, 128, 144);
	m_cmnColor143[127] = RGB(255, 250, 250);
	m_cmnColor143[128] = RGB(0, 255, 127);
	m_cmnColor143[129] = RGB(70, 130, 180);
	m_cmnColor143[130] = RGB(210, 180, 140);
	m_cmnColor143[131] = RGB(0, 128, 128);
	m_cmnColor143[132] = RGB(216, 191, 216);
	m_cmnColor143[133] = RGB(255, 99, 71);
	m_cmnColor143[134] = RGB(64, 224, 208);
	m_cmnColor143[135] = RGB(238, 130, 238);
	m_cmnColor143[136] = RGB(245, 222, 179);
	m_cmnColor143[137] = RGB(255, 255, 255);
	m_cmnColor143[138] = RGB(245, 245, 245);
	m_cmnColor143[139] = RGB(255, 255, 0);
	m_cmnColor143[140] = RGB(139, 205, 50);
	m_cmnColor143[141] = RGB(240, 248, 255);
	m_cmnColor143[142] = RGB(250, 235, 215);
	m_cmnColor143[143] = RGB(0, 255, 255);

	//

	m_cmnClrName143[0] = _T("Red");
	m_cmnClrName143[1] = _T("Green");
	m_cmnClrName143[2] = _T("Blue");
	m_cmnClrName143[3] = _T("colAquamarine");
	m_cmnClrName143[4] = _T("colAzure");
	m_cmnClrName143[5] = _T("colBeige");
	m_cmnClrName143[6] = _T("colBisque");
	m_cmnClrName143[7] = _T("colBlack");
	m_cmnClrName143[8] = _T("colBlanchedAlmond");
	m_cmnClrName143[9] = _T("colBlue");
	m_cmnClrName143[10] = _T("colBlueViolet");
	m_cmnClrName143[11] = _T("colBrown");
	m_cmnClrName143[12] = _T("colBurlywood");
	m_cmnClrName143[13] = _T("colCadetBlue");
	m_cmnClrName143[14] = _T("colChartreuse");
	m_cmnClrName143[15] = _T("colChocolate");
	m_cmnClrName143[16] = _T("colCoral");
	m_cmnClrName143[17] = _T("colCornflowerBlue");
	m_cmnClrName143[18] = _T("colCornsilk");
	m_cmnClrName143[19] = _T("colCrimson");
	m_cmnClrName143[20] = _T("colCyan");
	m_cmnClrName143[21] = _T("colDarkBlue");
	m_cmnClrName143[22] = _T("colDarkCyan");
	m_cmnClrName143[23] = _T("colDarkGoldenRod");
	m_cmnClrName143[24] = _T("colDarkGray");
	m_cmnClrName143[25] = _T("colDarkGreen");
	m_cmnClrName143[26] = _T("colDarkKhaki");
	m_cmnClrName143[27] = _T("colDarkMagenta");
	m_cmnClrName143[28] = _T("colDarkOliveGreen");
	m_cmnClrName143[29] = _T("colDarkOrange");
	m_cmnClrName143[30] = _T("colDarkOrchid");
	m_cmnClrName143[31] = _T("colDarkRed");
	m_cmnClrName143[32] = _T("colDarkSalmon");
	m_cmnClrName143[33] = _T("colDarkSeaGreen");
	m_cmnClrName143[34] = _T("colDarkSlateBlue");
	m_cmnClrName143[35] = _T("colDarkSlateGray");
	m_cmnClrName143[36] = _T("colDarkTurquoise");
	m_cmnClrName143[37] = _T("colDarkViolet");
	m_cmnClrName143[38] = _T("colDeepPink");
	m_cmnClrName143[39] = _T("colDeepSkyBlue");
	m_cmnClrName143[40] = _T("colDimGray");
	m_cmnClrName143[41] = _T("colDodgerBlue");
	m_cmnClrName143[42] = _T("colFireBrick");
	m_cmnClrName143[43] = _T("colFloralWhite");
	m_cmnClrName143[44] = _T("colForestGreen");
	m_cmnClrName143[45] = _T("colFuchsia");
	m_cmnClrName143[46] = _T("colGainsboro");
	m_cmnClrName143[47] = _T("colGhostWhite");
	m_cmnClrName143[48] = _T("colGold");
	m_cmnClrName143[49] = _T("colGoldenRod");
	m_cmnClrName143[50] = _T("colGray");
	m_cmnClrName143[51] = _T("colGreen");
	m_cmnClrName143[52] = _T("colGreenYellow");
	m_cmnClrName143[53] = _T("colHoneyDew");
	m_cmnClrName143[54] = _T("colHotPink");
	m_cmnClrName143[55] = _T("colIndianRed");
	m_cmnClrName143[56] = _T("colIndigo");
	m_cmnClrName143[57] = _T("colIvory");
	m_cmnClrName143[58] = _T("colKhaki");
	m_cmnClrName143[59] = _T("colLavender");
	m_cmnClrName143[60] = _T("colLavenderBlush");
	m_cmnClrName143[61] = _T("colLawngreen");
	m_cmnClrName143[62] = _T("colLemonChiffon");
	m_cmnClrName143[63] = _T("colLightBlue");
	m_cmnClrName143[64] = _T("colLightCoral");
	m_cmnClrName143[65] = _T("colLightCyan");
	m_cmnClrName143[66] = _T("colLightGoldenRodYellow");
	m_cmnClrName143[67] = _T("colLightGreen");
	m_cmnClrName143[68] = _T("colLightGrey");
	m_cmnClrName143[69] = _T("colLightPink");
	m_cmnClrName143[70] = _T("colLightSalmon");
	m_cmnClrName143[71] = _T("colLightSeaGreen");
	m_cmnClrName143[72] = _T("colLightSkyBlue");
	m_cmnClrName143[73] = _T("colLightSlateGray");
	m_cmnClrName143[74] = _T("colLightSteelBlue");
	m_cmnClrName143[75] = _T("colLightYellow");
	m_cmnClrName143[76] = _T("colLime");
	m_cmnClrName143[77] = _T("colLimeGreen");
	m_cmnClrName143[78] = _T("colLinen");
	m_cmnClrName143[79] = _T("colMagenta");
	m_cmnClrName143[80] = _T("colMaroon");
	m_cmnClrName143[81] = _T("colMediumAquamarine");
	m_cmnClrName143[82] = _T("colMediumBlue");
	m_cmnClrName143[83] = _T("colMediumOrchid");
	m_cmnClrName143[84] = _T("colMediumPurple");
	m_cmnClrName143[85] = _T("colMediumSeaGreen");
	m_cmnClrName143[86] = _T("colMediumSlateBlue");
	m_cmnClrName143[87] = _T("colMediumSpringGreen");
	m_cmnClrName143[88] = _T("colMediumTurquoise");
	m_cmnClrName143[89] = _T("colMediumVioletRed");
	m_cmnClrName143[90] = _T("colMidnightBlue");
	m_cmnClrName143[91] = _T("colMintCream");
	m_cmnClrName143[92] = _T("colMistyRose");
	m_cmnClrName143[93] = _T("colMoccasin");
	m_cmnClrName143[94] = _T("colNavajoWhite");
	m_cmnClrName143[95] = _T("colNavy");
	m_cmnClrName143[96] = _T("colNavyblue");
	m_cmnClrName143[97] = _T("colOldLace");
	m_cmnClrName143[98] = _T("colOlive");
	m_cmnClrName143[99] = _T("colOliveDrab");
	m_cmnClrName143[100] = _T("colOrange");
	m_cmnClrName143[101] = _T("colOrangeRed");
	m_cmnClrName143[102] = _T("colOrchid");
	m_cmnClrName143[103] = _T("colPaleGoldenRod");
	m_cmnClrName143[104] = _T("colPaleGreen");
	m_cmnClrName143[105] = _T("colPaleTurquoise");
	m_cmnClrName143[106] = _T("colPaleVioletRed");
	m_cmnClrName143[107] = _T("colPapayaWhip");
	m_cmnClrName143[108] = _T("colPeachPuff");
	m_cmnClrName143[109] = _T("colPeru");
	m_cmnClrName143[110] = _T("colPink");
	m_cmnClrName143[111] = _T("colPlum");
	m_cmnClrName143[112] = _T("colPowderBlue");
	m_cmnClrName143[113] = _T("colPurple");
	m_cmnClrName143[114] = _T("colRed");
	m_cmnClrName143[115] = _T("colRosyBrown");
	m_cmnClrName143[116] = _T("colRoyalBlue");
	m_cmnClrName143[117] = _T("colSaddleBrown");
	m_cmnClrName143[118] = _T("colSalmon");
	m_cmnClrName143[119] = _T("colSandyBrown");
	m_cmnClrName143[120] = _T("colSeaGreen");
	m_cmnClrName143[121] = _T("colSeaShell");
	m_cmnClrName143[122] = _T("colSienna");
	m_cmnClrName143[123] = _T("colSilver");
	m_cmnClrName143[124] = _T("colSkyBlue");
	m_cmnClrName143[125] = _T("colSlateBlue");
	m_cmnClrName143[126] = _T("colSlateGray");
	m_cmnClrName143[127] = _T("colSnow");
	m_cmnClrName143[128] = _T("colSpringGreen");
	m_cmnClrName143[129] = _T("colSteelBlue");
	m_cmnClrName143[130] = _T("colTan");
	m_cmnClrName143[131] = _T("colTeal");
	m_cmnClrName143[132] = _T("colThistle");
	m_cmnClrName143[133] = _T("colTomato");
	m_cmnClrName143[134] = _T("colTurquoise");
	m_cmnClrName143[135] = _T("colViolet");
	m_cmnClrName143[136] = _T("colWheat");
	m_cmnClrName143[137] = _T("colWhite");
	m_cmnClrName143[138] = _T("colWhiteSmoke");
	m_cmnClrName143[139] = _T("colYellow");
	m_cmnClrName143[140] = _T("colYellowGreen");
	m_cmnClrName143[141] = _T("colAliceBlue");
	m_cmnClrName143[142] = _T("colAntiqueWhite");
	m_cmnClrName143[143] = _T("colAqua");


	//

}

CADRindex2Color::~CADRindex2Color(void)
{
	for(int mk=0; mk < 0xF; mk++){
		if(m_ppColor256M[mk])::free(m_ppColor256M[mk]);
	}
	free(this->m_ppColor256M);
	this->m_ppColor256M = NULL;
}


COLORREF CADRindex2Color::getCommonColor(int i)
{
	if (i < 0) return 0;
	if (i > 143) return 0;

	return m_cmnColor143[i];
}
