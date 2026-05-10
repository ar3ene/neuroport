#pragma once
#include <assert.h>

#ifndef    PI
#  define PI        3.14159265359
#  define PI_HALF   1.5707963268  //piOtwo
#endif
#define MUtil_Pi       3.14159265358979323846264338327950288419716 //PIE
#define piOtwo 			( MUtil_Pi / 2.0 )
#define MUtil_PiBy180   0.017453292519943295769
#define MUtil_180ByPi   57.29577951308232088
#define MUtil_PiBy2     1.57079632679489661923 	
#define MUtil_PiBy180   0.017453292519943295769
#define MUtil_PiX1      3.14159265358979323846
#define MUtil_PiX1_5    4.71238898038468985769
#define MUtil_PiX2      6.28318530717958647692
#define MUtil_ZERO      1e-20 					
#define TINY_NO 		(1.0e-20)
#define MEG_ZERO 		(1.0e-100)   //DOUBLE RANGE +/– 1.7e308   //metisa

//Matlab eps == 2.2204e-016
#define DBL_EPSILON16        2.2204460492503131e-016 /* smallest such that 1.0+DBL_EPSILON16 != 1.0 */
#define EPSILON10            1.0e-10		/* machine accuracy for single term to be called zero		*/
#define EPSILON9             1.0e-9		/* machine accuracy for single term to be called zero		*/
#define EPSILON8             1.0e-8		/* machine accuracy for single term to be called zero		*/
#define SMALLX04             1.0e-4     //small;
#define SVD_TRUNC06          1.0e-6		/* trunctuate singular values smaller than this	(relative to largest)	*/

#define TINY_FLOATXJ        1.0e-7
#define TINY_DOUBLEXJ       1.0e-16
#define DEQUAL(a,b) (fabs((a)-(b)) < TINY_DOUBLEXJ)
#define FEQUAL(a,b) (fabs((a)-(b)) < TINY_FLOATXJ)

#define SHFT3(a,b,c,d) (a)=(b);(b)=(c);(c)=(d);
#define DSQR(a)  (a*a)
//#define SQR(a)   (a*a)
#define ROTATE(a,i,j,k,l) g=a[i][j];h=a[k][l];a[i][j]=g-s*(h+g*tau);a[k][l]=h+s*(g-h*tau);
#define SWAP(a,b) {double tmp = a; a = b; b = tmp;}

//#define IDX2C(r,c,Rsz) (((c)*(Rsz))+(r)) // row “i” and column “j”, ld->leading dimension ( rows)
#define IDX2C(i,j,ld) (((j)*(ld))+(i))	  

#define FREE_ARYX(x) {if(x){delete []x;x=NULL;}}
#define FREE_MTXX(ppX,nRow,nCol) {  for(int r=0; r < nRow; r++){if(ppX[r]){delete []ppX; ppX=NULL;}} free PPX; ppX=NULL;}


#define MTXINVS_TYPEMM_JX01     0 
#define MTXINVS_TYPEMM_SVD      1 
#define MTXINVS_TYPEMM_QRD      2
#define MTXINVS_TYPEMM_LUD      3
#define MTXINVS_TYPEMM_CTF      4
#define MTXINVS_TYPEMM_TAO      5 
#define MTXINVS_TYPEMM_EM       6 
#define MTXINVS_TYPEMM_XJX      7          //My localization methods
#define MTXINVS_TYPEMM_DN0      8          //My localization methods

#define MTXINVS_TYPEMN_JX01            0
#define MTXINVS_TYPEMN_SVD             1        //using singlular value decomposition;
#define MTXINVS_TYPEMN_QRD             2         //QR decomposition;
#define MTXINVS_TYPEMN_MORPNRS         3         //using moore-penrose psuedoinverse;


#define EVD_MODE_00                   0
#define EVD_MODE_01                   1
#define EVD_MODE_02                   2


#define COVARIANCE_TYPE1 0
#define COVARIANCE_TYPE2 1
#define COVARIANCE_TYPE3 2
#define COVARIANCE_TYPE4 3
#define COVARIANCE_TYPE5 4


#define CORRELATION_TYPE1 0
#define CORRELATION_TYPE2 1
#define CORRELATION_TYPE3 2



//for cuda project without windows;
#ifndef ASSERT
#define ASSERT(x) assert(x)
#endif // !ASSERT

#ifndef NULL
#define NULL nullptr
#endif // !NULL

#ifndef TRACEM
#define TRACEM(x) 	OutputDebugStringA(x);
////#define TRACEA(x) 	OutputDebugStringA(x);
////#define TRACEW(x) 	OutputDebugStringW(x);
//void TRACEM(const char * pszFormat, ...);
//{
//
//	static char s_acBuf[2048]; // this here is a caveat!
//	int nOutputLength;
//
//	va_list _args;
//	va_start(_args, pszFormat);
//
//	nOutputLength = vsnprintf(s_acBuf, sizeof(s_acBuf), pszFormat, _args);
//	if (nOutputLength < 0)
//		OutputDebugStringA( "Mecurer messsage buffer was not long enough!\n");
//	OutputDebugStringA(s_acBuf);
//
//	va_end(_args);
//}
#endif // !TRACE


class CDefineMathMtrixAlgbr {
public:
	CDefineMathMtrixAlgbr();
	~CDefineMathMtrixAlgbr();
};

