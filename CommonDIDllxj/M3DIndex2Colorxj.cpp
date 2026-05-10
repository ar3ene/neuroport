#include "stdafx.h"
#include "M3DIndex2Colorxj.h"

CM3DIndex2Colorxj::CM3DIndex2Colorxj(void)
{

	//512;
	for(int i=0; i < 512; i++){
		if(i <= 255){
			//rgb order;
			m_dJ512P[i][0] = i/256.0;//RGB(i,0,0);
			m_dJ512P[i][1] = 0;
			m_dJ512P[i][2] = 0;
			m_dJ512P[i][3] = 1.0;//a

			m_dJ512N[i][0] = 0;
			m_dJ512N[i][1] = 0;
			m_dJ512N[i][2] = i/256.0;
			m_dJ512N[i][3] = 1.0;//a

			m_CJ512P[i] = RGB(i,0,0);
			m_CJ512N[i] = RGB(0,0,i);

			continue;
		}else if(i <= 380){
			double c = (i-255)*2;  //255 + (255/2) = 255 + 126
			if(c > 255) c= 255;

			m_dJ512P[i][0] = 1.0;//RGB(i,0,0);
			m_dJ512P[i][1] = c/256.0;
			m_dJ512P[i][2] = 0;
			m_dJ512P[i][3] = 1.0;//a

			m_dJ512N[i][0] = 0;
			m_dJ512N[i][1] = c/256.;
			m_dJ512N[i][2] = 1.0;
			m_dJ512N[i][3] = 1.0;//a

 			m_CJ512P[i] = RGB(255,c,0);
			m_CJ512N[i] = RGB(0,c,255);

			continue;
		}else{
			double c = (i - 280)*2;
			if(c > 255) c = 255;

			m_dJ512P[i][0] = 1.0;//RGB(i,0,0);
			m_dJ512P[i][1] = 1.0;
			m_dJ512P[i][2] = c/256.0;
			m_dJ512P[i][3] = 1.0;//a

			m_dJ512N[i][0] = c/256.0;
			m_dJ512N[i][1] = 1.0;
			m_dJ512N[i][2] = 1.0;
			m_dJ512N[i][3] = 1.0;//a

 			m_CJ512P[i] = RGB(255,255,c);
			m_CJ512N[i] = RGB(c,255,255);

		}
	}

	//510;
 	for(int i=0; i < 512; i++){
		if(i <= 255){   //0-255;
			//rgb order;
			m_d510P[i][0] = i/256.0;//RGB(i,0,0);
			m_d510P[i][1] = 0.0;
			m_d510P[i][2] = 0.0;
			m_d510P[i][3] = 1.0;//a

			m_d510N[i][0] = 0.0;
			m_d510N[i][1] = 0.0;
			m_d510N[i][2] = i/256.0;
			m_d510N[i][3] = 1.0;

			this->m_C510P[i] = RGB(i,0,0);
			this->m_C510N[i] = RGB(0,0,i);
			continue;
		}else if(i <= 510){  //256->510 
				double di = (i-255);//1-254;

				m_d510P[i][0] = 1.0;//RGB(i,0,0);
				m_d510P[i][1] = di/256.0;
				m_d510P[i][2] = 0.0;
				m_d510P[i][3] = 1.0;//a

				m_d510N[i][0] = 0.0;
				m_d510N[i][1] = di/256.0;
				m_d510N[i][2] = 1.0;
				m_d510N[i][3] = 1.0;

				int ii = (i-255);;
				this->m_C510P[i] = RGB(255,ii,0);
				this->m_C510N[i] = RGB(0,ii,255);
				continue;
		}else{
				m_d510P[i][0] = 1.0;//RGB(i,0,0);
				m_d510P[i][1] = 1.0;
				m_d510P[i][2] = 0.0;
				m_d510P[i][3] = 1.0;//a

				m_d510N[i][0] = 0.0;
				m_d510N[i][1] = 1.0;
				m_d510N[i][2] = 1.0;
				m_d510N[i][3] = 1.0;
				this->m_C510P[i] = RGB(255,255,0);
				this->m_C510N[i] = RGB(0,255,255);
			 
		}
	}

	this->m_nCI510 = 0;
	this->m_bPositive = true;

}

CM3DIndex2Colorxj::~CM3DIndex2Colorxj(void)
{
}
