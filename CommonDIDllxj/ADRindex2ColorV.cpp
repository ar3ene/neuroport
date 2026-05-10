#include "stdafx.h"
#include "ADRindex2ColorV.h"

CADRindex2ColorV::CADRindex2ColorV(void)
{
	//*******************************/
	for(int i=0; i < 126; i++){
		m_cR126[i] = RGB(126+i,0,0);
	}
	for(int i=0; i < 126; i++){
		m_cR2BG[i] = RGB(126-i, i,i);
	}

	//*****************************/
	for(int i=0; i < 126; i++){
		m_cG126[i] = RGB(0,126+i,0);
	}
	for(int i=0; i < 126; i++){
		m_cG2RB[i] = RGB(i, 126-i,i);
	}

	//*****************************/
	for(int i=0; i < 126; i++){
		m_cB126[i] = RGB(0,0,126+i);
	}
	for(int i=0; i < 126; i++){
		m_cB126[i] = RGB(i,i, 126-i);
	}

}

CADRindex2ColorV::~CADRindex2ColorV(void)
{

}
