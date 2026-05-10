#pragma once


#define DBL_MAXXJ 10e37  
#define DBL_MINXJ 10e-37
#define EPSYLON   1.0e-8
#define TINYXJ    1e-18 //200

//#define H(w) ( (w>0.0) ? 1.0 : 0.0 ) /* Heaviside step function */
#ifndef M_PI
#define M_PI     3.1415926535897932384626433832795 	  //#	define pi	3.1415926535897932384626434
#endif

#ifndef TWOPI
#define TWOPI 6.2831853071795865
#endif

#define PI2XSQRT  2.506628275  //sqrt(2.0*3.14)
#define PI2XDVD1  0.159154943  //1.0/(2.0*3.14)
#define PIPOWM025 0.751125544  //pow(PI,-0.25)  or PI^(-1/4) 

#define WAVELETS_DELTARANGE  0.5
#define WAVELET_SQRT3        1.732051
#define WAVELET_SQRT2        1.414214  //sqrt(2.0);
#define GABOR_SQRT2          1.4142135623730950488// 16887 24209 69807 85696 71875 37694 80731 7667973799  //sqrt(2.0);
#define SQURE(a)  (a*a)
//morlet frequency to scale ratio 0.1589

#define CWT_SIGMA_MINI   1.0
#define NYQUIST_POINTS   2.08  //3.0     //=SampleRate/3; each side has 1, take one in the middle;
#define DATASIZE2FRQ_RAT 2.0     //=SampleRate/(datasize/2); each side has 1, take one in the middle;
#define MIN_ACUM_NUM     2     //=SampleRate/(datasize/2); each side has 1, take one in the middle;

#define FFT_PAD_ZERO        0
#define FFT_PAD_AVERAGE		1

#define PREDATAPRCS_MOD_NONE        0
#define PREDATAPRCS_MOD_DCOFF		1
#define PREDATAPRCS_MOD_COSIN1		2
#define PREDATAPRCS_MOD_COSIN2		3

#define FT_DIR_FORWARD 1    //dir =  1 gives forward transform
#define FT_DIR_REVERSE -1   //dir = -1 gives reverse transform 

enum FourierTrnsfmDir{ 
	FTDIR_FORWARD=0, // Forward direction of Fourier transformation.
	FTDIR_INVERSE 	//Backward direction of Fourier transformation.
};

#define WAVELET_DIR_FORWARD   1
#define WAVELET_DIR_INVERSE  -1 //2

#define TF_COMPUT_MODE_SAFE          0
#define TF_COMPUT_MODE_ACURATE       1
#define TF_COMPUT_MODE_NORMAL        2
#define TF_COMPUT_MODE_FAST          3
#define TF_COMPUT_MODE_OPTIMIZE      4
//this is corresponding to 

//continue time-frequency algorithm class
#define CTF_ALGORITHM_NONE     -1
#define CTF_ALGORITHM_CWT       0  //continious wavelet transform
#define CTF_ALGORITHM_S_TRANSFM 1  //S-transform;
#define CTF_ALGORITHM_MARCHPURS 2   //marching pursuit (MP);
#define CTF_ALGORITHM_MOVEAVRG  3	

#define CWT_CMP_NONE          -1	
#define CWT_CMP_MORLET         0		//1;
#define CWT_CMP_PAUL           1        //1-5;
#define CWT_CMP_GAUSS          2        //1-10
#define CWT_CMP_ESHANNON       3
#define CWT_CMP_SHANNON        4

#define CWTX_MORLET_UNKNOWN -1 	   
#define CWTX_MORLET_STD1P01 0 	  //by Timothy Masters;
#define CWTX_MORLET_STD2P01 1 	  //others
#define CWTX_MORLET_STD2P02 2 
#define CWTX_MORLET_STD2P03 3 
#define CWTX_MORLET_STD3P01 4 
#define CWTX_MORLET_STD3P02 5 
#define CWTX_MORLET_STD3P03 6 

#define ST_CMP_NONE             -1	
#define ST_CMP_DFT               0		//1;
#define ST_CMP_FFTW              1        //1-5;

#define CWT_REAL_NONE           -1	
#define CWT_REAL_MORLET          0
#define CWT_REAL_HAAR            1
#define CWT_REAL_FRHAT           2
#define CWT_REAL_MEXHAT          3
#define CWT_REAL_SPLASH          4
#define CWT_REAL_POISSON         5
#define CWT_REAL_GAUSS           6 //1-10

//Bock time frequency algorithms;
#define BTF_CMP_NONE                      -1
#define BTF_CMP_DFTstd                     0
#define BTF_CMP_DFTmix                     1
#define BTF_CMP_DFT2FFTsing                2
#define BTF_CMP_DFT2FFTnl                  3
#define BTF_CMP_FFT4DFTct                  4

#define BTF_CMP_FFTstd                     5
#define BTF_CMP_FFTvsm                     6

#define BTF_GABOR_NONE               -1
#define BTF_GABOR_STD                0
#define BTF_GABOR_GSN                1
#define BTF_GABOR_HAN                2

#define TFA_SPCTM_STORE_TYPE_NONE      -1       //time-frequency analysis store results type;
#define TFA_SPCTM_STORE_TYPE_REALTIME   0		//real-time store (time-information is precisely stored);
#define TFA_SPCTM_STORE_TYPE_CUMULATE   1		//cumulated (less time information);
#define TFA_SPCTM_STORE_TYPE_SEQUENCE   2		//cumulated (less time information);
#define TFA_SPCTM_STORE_TYPE_RLTMWVCRS  3		//real-time and wave-cross

#define ACUM_SPCTM_SIZE_MIN      1
#define ACUM_SPCTM_SIZE_DEFAULT  200

#define FT_PREWND_RECTANGLE  0	 //Square;
#define FT_PREWND_WELCH1     1	 //Welch;
#define FT_PREWND_WELCH2     2	 //Welch;
#define FT_PREWND_WELCH3     3	 //Welch;
#define FT_PREWND_PARZEN     4	 //Parzen;
#define FT_PREWND_BARTLETT    5	 //Parzen;
#define FT_PREWND_HANN        6	 //Parzen;
#define FT_PREWND_HAMMING     7	 //Parzen;
#define FT_PREWND_KAISER     8	 //Parzen;
#define FT_PREWND_GAUSSIAN1    9	 //Parzen;
#define FT_PREWND_GAUSSIAN2    10	 //Parzen;
#define FT_PREWND_TIMAS_XIANG    11	 //Parzen;

#define FT_POST_PRCS_NONE      0
#define FT_POST_PRCS_H0ZERO    1	 //set the H1(spectral[f0] = 0;
#define FT_POST_PRCS_H0MEAN    2	 //set the H1(spectral[f0] = mean or average value;
#define FT_POST_PRCS_H0RMS     3	 //set the H1(spectral[f0] = mean or average value;

#define FT_MIN_WT4NML 0.0000004 

#define WAVELET_MINI_SAMPLES 7 //4
#define WAVELET_MAX_SAMPLES 765536 //4

#define FOURIER_TSF_MINI_SAMPLES 32 //2^5
#define FOURIER_TSF_MAX_SAMPLES 1048576 //2^20

#define WAVELET_MINI_SCALES  1
#define CWT_KERNEL_SIZE_MAX	 65536 //4096 //2^12 65536 //2^16
#define CWT_KERNEL_SIZE_MIN	 2          //2^1

#define CWT_NUM_SCAL_MAX 16         //2^64

#define TFA_MIN_DATAPOINTS 8	//the input data can be very big, but must larger than 8?

#define TFA_BLK_MIN           4 
#define TFA_BLK_MAX           8192		//2^13

#define TFA_WND_MIN           2 
#define TFA_WND_Max           4096 

#define TFA_TAU_MIN           1 		//WINDOW SHIFT step
#define TFA_TAU_MAX           2048 

#define TFA_SPCTM_TIME_MIN    1 		//store results (standard or accumulated)
#define TFA_SPCTM_TIME_MAX    8191 		//= 1+  (TFA_BLK_MAX-TFA_WND_MIN)/TFA_TAU_MIN;

#define TFA_KERNEL_SIZE_MIN    1 		//store results (standard or accumulated)
#define TFA_KERNEL_SIZE_MAX    8191 	//= 1+  (TFA_BLK_MAX-TFA_WND_MIN)/TFA_TAU_MIN;

#define TFA_TIMEDATA_SIZE_MAX    144000000 		//= 12K*20 minutes;

//normalize phase
#define TFA_RIP_POWER     0	   //Power
#define TFA_RIP_PHASE     1	   //Phase
#define TFA_RIP_PS_PHAS   2    //Power with phase sign;
#define TFA_RIP_PS_REAL   3	   //Power with real sign
#define TFA_RIP_PS_IMAG   4    //Power with imaging sign;
#define TFA_RIP_KURT_POWER    5    //Kurtosis of real, imaging and Power 
#define TFA_RIP_KURT_POWERX   6	   //Kurtosis of real, imaging and   real x imag kurtosis 
#define TFA_RIP_KURT_PHASE    7     //Kurtosis of real, imaging and Phase 
#define TFA_RIP_KURT_PHASEX   8	   //Kurtosis of real, imaging and   real x imag kurtosis 
#define TFA_RIP_SKEW_POWER    9    //Skewness of real, imaging and Power 
#define TFA_RIP_SKEW_POWERX   10   //Skewness of real, imaging and   real x imag kurtosis 
#define TFA_RIP_SKEW_PHASE    11   //Skewness of real, imaging and Phase 
#define TFA_RIP_SKEW_PHASEX   12   //Skewness of real, imaging and   real x imag kurtosis 
#define TFA_RIP_SD_POWER    13    //Skewness of real, imaging and Power 
#define TFA_RIP_SD_POWERX   14   //Skewness of real, imaging and   real x imag kurtosis 
#define TFA_RIP_SD_PHASE    15   //Skewness of real, imaging and Phase 
#define TFA_RIP_SD_PHASEX   16   //Skewness of real, imaging and   real x imag kurtosis 

#define FOURIER_TYPE_FFT 0
#define FOURIER_TYPE_DFT 1

#define FT_TYPE_MODE_STD 0
#define FT_TYPE_MODE_PRO 1

#define SQRT2 1.4142135623730950488016887  //= root2 = sqrt(2.0)



// define frequency bands for standard multi-frequency analysis;
#define MFBTXT_INFRASLOW		_T("Infra-Slow(0-0.05 Hz")
#define MFBTXT_SLOW_WAVE		_T("Slow(0.05-1.0 Hz")
#define MFBTXT_DELTA		_T("Delta(1-4 Hz")
#define MFBTXT_THETA		_T("Theta(4-8 Hz")
#define MFBTXT_ALPHA		_T("Alpha(8-12 Hz")
#define MFBTXT_BETA		_T("Beta(12-30 Hz")
#define MFBTXT_LOW_GAMMA		_T("Low-Gamma(30-70 Hz")
#define MFBTXT_HIGH_GAMMA		_T("High-Gamma(70-150 Hz")
//specifics
#define MFBTXT_SPIKE    _T("Spike(14-72 Hz")
#define MFBTXT_HFOS    _T("HFO(80-600 Hz")
#define MFBTXT_RIPPLE		_T("Ripple(80-250 Hz")
#define MFBTXT_FAST_RIPPLE    _T("Fast Ripple(250-600 Hz")
#define MFBTXT_VHFO    _T("VHFO(>600 Hz")



class CDefineTimFrqxj
{
public:
	CDefineTimFrqxj();
	~CDefineTimFrqxj();
public:
};

