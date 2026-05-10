#include "stdafx.h"
#include "EEGelectrode.h"

#define EEG_POS_NAMEXYZ_ME 56
ELCTD_POS_NAME_PXYZ EegPosNameXYZ_ME[] =	//44+8+4
{
	{ _T("FP1"), 30, 70.84885, -104.70795, CHNL_TYPE_EEG_SNSR },
	{ _T("FP2"), -30, 71.47003, -105.19913, CHNL_TYPE_EEG_SNSR },
	{ _T("F3"), 56.33652, 111.80359, -59.12506, CHNL_TYPE_EEG_SNSR },
	{ _T("F4"), -53.79196, 115.24002, -59.14627, CHNL_TYPE_EEG_SNSR },
	{ _T("C3"), 73.39218, 117.82791, 7.74994, CHNL_TYPE_EEG_SNSR },
	{ _T("C4"), -69.77783, 120.59814, 11.16196, CHNL_TYPE_EEG_SNSR },
	{ _T("P3"), 58.04962, 90.87418, 70.72357, CHNL_TYPE_EEG_SNSR },
	{ _T("P4"), -52.92053, 91.36627, 72.34375, CHNL_TYPE_EEG_SNSR },
	{ _T("O1"), 26.81717, 36.34674, 96.58279, CHNL_TYPE_EEG_SNSR },
	{ _T("O2"), -26.47095, 38.18619, 96.38092, CHNL_TYPE_EEG_SNSR },
	{ _T("F7"), 72.69882, 56.2587, -55.7489, CHNL_TYPE_EEG_SNSR  },
	{ _T("F8"), -70.76645, 58.79044, -58.23456, CHNL_TYPE_EEG_SNSR },
	{ _T("T3"), 85.19843, 44.54773, -2.21771, CHNL_TYPE_EEG_SNSR },
	{ _T("T4"), -83.14825, 44.76944, -2.4704, CHNL_TYPE_EEG_SNSR },
	{ _T("T5"), 86.19843, 44.54773, -2.21771, CHNL_TYPE_EEG_SNSR },
	{ _T("T6"), -84.14825, 44.76944, -2.4704, CHNL_TYPE_EEG_SNSR },
	{ _T("T7"), 86.19843, 44.54773, -2.21771, CHNL_TYPE_EEG_SNSR },
	{ _T("T8"), -84.14825, 44.76944, -2.4704, CHNL_TYPE_EEG_SNSR },
	{ _T("P7"), 71.77689, 36.46164, 54.66278, CHNL_TYPE_EEG_SNSR },
	{ _T("P8"), -73.06992, 38.43689, 53.74619, CHNL_TYPE_EEG_SNSR },
	{ _T("CZ"), 7.43439, 151.83792, 14.09561, CHNL_TYPE_EEG_SNSR },
	{ _T("FZ"), 5.10071, 134.61945, -63.15979, CHNL_TYPE_EEG_SNSR },
	{ _T("PZ"), 3.71292, 111.62399, 80.86029, CHNL_TYPE_EEG_SNSR },
	{ _T("FCZ"), 6.47705, 149.67178, -23.54965, CHNL_TYPE_EEG_SNSR },
	{ _T("CPZ"), 4.15268, 142.38602, 50.98053, CHNL_TYPE_EEG_SNSR },
	{ _T("CP3"), 69.87549, 108.77975, 42.55463, CHNL_TYPE_EEG_SNSR },
	{ _T("CP4"), -66.42838, 111.09009, 42.95868, CHNL_TYPE_EEG_SNSR },
	{ _T("CP5"), 69.87549, 108.77975, 42.55463, CHNL_TYPE_EEG_SNSR },
	{ _T("CP6"), -66.42838, 111.09009, 42.95868, CHNL_TYPE_EEG_SNSR },
	{ _T("FC3"), 61.40747, 149.67041, -24.53873, CHNL_TYPE_EEG_SNSR },
	{ _T("FC4"), -61.40747, 119.88113, -25.88272, CHNL_TYPE_EEG_SNSR },
	{ _T("TP7"), 81.17645, 40.16159, 27.42508, CHNL_TYPE_EEG_SNSR },
	{ _T("TP8"), -81.94855, 43.04276, 26.98288, CHNL_TYPE_EEG_SNSR },
	{ _T("OZ"), 1.63513, 35.24826, 99.88556, CHNL_TYPE_EEG_SNSR },
	{ _T("FT7"), 80.15945, 52.42661, -31.98151, CHNL_TYPE_EEG_SNSR },
	{ _T("FT8"), -78.01422, 54.50699, -30.46738, CHNL_TYPE_EEG_SNSR },

	{ _T("A1"), 90.92224, 0.8736, -33.5347, CHNL_TYPE_EEG_GRND },
	{ _T("A2"), -90.92224, 0.8736, -33.5347, CHNL_TYPE_EEG_GRND },

	//motor cortex
 	{ _T("FC1"), 1.63513, 35.24826, 99.88556, CHNL_TYPE_EEG_SNSR },
	{ _T("FC2"), 80.15945, 52.42661, -31.98151, CHNL_TYPE_EEG_SNSR },
	{ _T("CP1"), -78.01422, 54.50699, -30.46738, CHNL_TYPE_EEG_SNSR },
	{ _T("CP2"), -78.01422, 54.50699, -30.46738, CHNL_TYPE_EEG_SNSR },
	{ _T("FC5"), -78.01422, 54.50699, -30.46738, CHNL_TYPE_EEG_SNSR },
	{ _T("FC6"), -78.01422, 54.50699, -30.46738, CHNL_TYPE_EEG_SNSR },
	{ _T("CP5"), -78.01422, 54.50699, -30.46738, CHNL_TYPE_EEG_SNSR },
	{ _T("CP6"), -78.01422, 54.50699, -30.46738, CHNL_TYPE_EEG_SNSR },


	{ _T("VEOG"), 0, 0, -93.5347, CHNL_TYPE_EOG_CH },
	{ _T("HEOG"), 0, 0, -93.5347, CHNL_TYPE_EOG_CH },
	{ _T("Nasion"), 0, 0, -80, CHNL_TYPE_EEG_FIDUC_Pt },
	{ _T("LPA"), 75, 0, 0, CHNL_TYPE_EEG_FIDUC_Pt },
	{ _T("RPA"), -70, 0, 0, CHNL_TYPE_EEG_FIDUC_Pt },
	{ _T("Inion"), 0, 0, 80, CHNL_TYPE_EEG_FIDUC_Pt },

 	{ _T("Lext"), 30, 10, 0, CHNL_TYPE_EMG_CH },
	{ _T("Lflx"), 40, 0, -0, CHNL_TYPE_EMG_CH },
	{ _T("Rext"), -30, 10,0, CHNL_TYPE_EMG_CH },
	{ _T("Rflx"), -40, 0, -0, CHNL_TYPE_EMG_CH  }


};

#define EASY_CAP_ELECTRODE74  74
ELCTD_POS_NAME_PXYZ EasyCapElectrode74[] =	//74
{
	{ _T("Fp1"), 27, 36, -86, CHNL_TYPE_EEG_SNSR },
	{ _T("Fp2"), -27, 36, -86, CHNL_TYPE_EEG_SNSR },
	{ _T("F3"), 47, 80, -62, CHNL_TYPE_EEG_SNSR },
	{ _T("F4"), -47, 80, -62, CHNL_TYPE_EEG_SNSR },
	{ _T("C3"), 61, 97, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("C4"), -61, 97, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("P3"), 47, 80, 62, CHNL_TYPE_EEG_SNSR },
	{ _T("P4"), -47, 80, 62, CHNL_TYPE_EEG_SNSR },
	{ _T("O1"), 27, 36, 86, CHNL_TYPE_EEG_SNSR },
	{ _T("O2"), -27, 36, 86, CHNL_TYPE_EEG_SNSR },
	{ _T("F7"), 67, 36, -52, CHNL_TYPE_EEG_SNSR },
	{ _T("F8"), -67, 36, -52, CHNL_TYPE_EEG_SNSR },
	{ _T("T7"), 78, 36, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("T8"), -78, 36, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("P7"), 67, 36, 52, CHNL_TYPE_EEG_SNSR },
	{ _T("P8"), -67, 36, 52, CHNL_TYPE_EEG_SNSR },
	{ _T("Fz"), 0, 95, -67, CHNL_TYPE_EEG_SNSR },
	{ _T("Cz"), 0, 120, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("Pz"), 0, 95, 67, CHNL_TYPE_EEG_SNSR },
	{ _T("F1"), 24, 90, -65, CHNL_TYPE_EEG_SNSR },
	{ _T("F2"), -24, 90, -65, CHNL_TYPE_EEG_SNSR },
	{ _T("FC1"), 30, 110, -33, CHNL_TYPE_EEG_SNSR },
	{ _T("FC2"), -30, 110, -33, CHNL_TYPE_EEG_SNSR },
	{ _T("C1"), 34, 116, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("C2"), -34, 116, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("CP1"), 30, 110, 32, CHNL_TYPE_EEG_SNSR },
	{ _T("CP2"), -30, 110, 32, CHNL_TYPE_EEG_SNSR },
	{ _T("P1"), 24, 90, 65, CHNL_TYPE_EEG_SNSR },
	{ _T("P2"), -24, 90, 65, CHNL_TYPE_EEG_SNSR },
	{ _T("AF3"), 34, 64, -70, CHNL_TYPE_EEG_SNSR },
	{ _T("AF4"), -34, 64, -70, CHNL_TYPE_EEG_SNSR },
	{ _T("FC3"), 55, 94, -32, CHNL_TYPE_EEG_SNSR },
	{ _T("FC4"), -55, 94, -32, CHNL_TYPE_EEG_SNSR },
	{ _T("CP3"), 53, 94, 32, CHNL_TYPE_EEG_SNSR },
	{ _T("CP4"), -53, 94, 32, CHNL_TYPE_EEG_SNSR },
	{ _T("PO3"), 34, 64, 79, CHNL_TYPE_EEG_SNSR },
	{ _T("PO4"), -34, 64, 79, CHNL_TYPE_EEG_SNSR },
	{ _T("F5"), 58, 58, -59, CHNL_TYPE_EEG_SNSR },
	{ _T("F6"), -58, 58, -59, CHNL_TYPE_EEG_SNSR },
	{ _T("FC5"), 55, 66, -32, CHNL_TYPE_EEG_SNSR },
	{ _T("FC6"), -55, 66, -32, CHNL_TYPE_EEG_SNSR },
	{ _T("C5"), 74, 67, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("C6"), -74, 67, 0, CHNL_TYPE_EEG_SNSR },
	{ _T("CP5"), 72, 66, 27, CHNL_TYPE_EEG_SNSR },
	{ _T("CP6"), -72, 66, 27, CHNL_TYPE_EEG_SNSR },
	{ _T("P5"), 58, 58, 59, CHNL_TYPE_EEG_SNSR },
	{ _T("P6"), -58, 58, 59, CHNL_TYPE_EEG_SNSR },
	{ _T("AF7"), 50, 36, -72, CHNL_TYPE_EEG_SNSR },
	{ _T("AF8"), -50, 36, -72, CHNL_TYPE_EEG_SNSR },
	{ _T("FT7"), 76, 36, -28, CHNL_TYPE_EEG_SNSR },
	{ _T("FT8"), -76, 36, -28, CHNL_TYPE_EEG_SNSR },
	{ _T("TP7"), 76, 36, 28, CHNL_TYPE_EEG_SNSR },
	{ _T("TP8"), -76, 36, 28, CHNL_TYPE_EEG_SNSR },
	{ _T("PO7"), 50, 36, 72, CHNL_TYPE_EEG_SNSR },
	{ _T("PO8"), -50, 36, 72, CHNL_TYPE_EEG_SNSR },
	{ _T("F9"), 60, 0, -48, CHNL_TYPE_EEG_SNSR },
	{ _T("F10"), -60, 0, -48, CHNL_TYPE_EEG_SNSR },
	{ _T("FT9"), 69, 0, -25, CHNL_TYPE_EEG_SNSR },
	{ _T("FT10"), -69, 0, -25, CHNL_TYPE_EEG_SNSR },
	{ _T("TP9"), 73, 0, 25, CHNL_TYPE_EEG_SNSR },
	{ _T("TP10"), -73, 0, 25, CHNL_TYPE_EEG_SNSR },
	{ _T("P9"), 63, 0, 48, CHNL_TYPE_EEG_SNSR },
	{ _T("P10"), -63, 0, 48, CHNL_TYPE_EEG_SNSR },
	{ _T("PO9"), 47, 0, 67, CHNL_TYPE_EEG_SNSR },
	{ _T("PO10"), -47, 0, 67, CHNL_TYPE_EEG_SNSR },
	{ _T("O9"), 25, 0, 80, CHNL_TYPE_EEG_SNSR },
	{ _T("O10"), -25, 0, 80, CHNL_TYPE_EEG_SNSR },
	{ _T("Fpz"), 0, 36, -90, CHNL_TYPE_EEG_SNSR },
	{ _T("AFz"), 0, 69, -83, CHNL_TYPE_EEG_SNSR },
	{ _T("FCz"), 0, 113, -34, CHNL_TYPE_EEG_SNSR },
	{ _T("CPz"), 0, 113, 34, CHNL_TYPE_EEG_SNSR },
	{ _T("POz"), 0, 69, 83, CHNL_TYPE_EEG_SNSR },
	{ _T("Oz"), 0, 36, 90, CHNL_TYPE_EEG_SNSR },
	{ _T("Iz"), 0, 0, 86, CHNL_TYPE_EEG_SNSR } 


};

ELCTD_POS_NAME_PXYZ EegPosNameXYZ32[] =
{
	{ _T("FP1"), -30.22797, 104.70795, 70.84885, CHNL_TYPE_EEG_SNSR },
	{ _T("FP2"), 22.76825, 105.19913, 71.47003, CHNL_TYPE_EEG_SNSR },
	{ _T("F3"), -56.33652, 59.12506, 111.80359, CHNL_TYPE_EEG_SNSR },
	{ _T("F4"), 53.79196, 59.14627, 115.24002, CHNL_TYPE_EEG_SNSR },
	{ _T("C3"), -73.39218, -7.74994, 117.82791, CHNL_TYPE_EEG_SNSR },
	{ _T("C4"), 69.77783, -11.16196, 120.59814, CHNL_TYPE_EEG_SNSR },
	{ _T("P3"), -58.04962, -70.72357, 90.87418, CHNL_TYPE_EEG_SNSR },
	{ _T("P4"), 52.92053, -72.34375, 91.36627, CHNL_TYPE_EEG_SNSR },
	{ _T("O1"), -26.81717, -96.58279, 36.34674, CHNL_TYPE_EEG_SNSR },
	{ _T("O2"), 26.47095, -96.38092, 38.18619, CHNL_TYPE_EEG_SNSR },
	{ _T("F7"), -72.69882, 55.7489, 56.2587, CHNL_TYPE_EEG_SNSR },
	{ _T("F8"), 70.76645, 58.23456, 58.79044, CHNL_TYPE_EEG_SNSR },
	{ _T("T7"), -86.19843, 2.21771, 44.54773, CHNL_TYPE_EEG_SNSR },
	{ _T("T8"), 84.14825, 2.4704, 44.76944, CHNL_TYPE_EEG_SNSR },
	{ _T("P7"), -71.77689, -54.66278, 36.46164, CHNL_TYPE_EEG_SNSR },
	{ _T("P8"), 73.06992, -53.74619, 38.43689, CHNL_TYPE_EEG_SNSR },
	{ _T("CZ"), -7.43439, -14.09561, 151.83792, CHNL_TYPE_EEG_SNSR },
	{ _T("FZ"), -5.10071, 63.15979, 134.61945, CHNL_TYPE_EEG_SNSR },
	{ _T("PZ"), -3.71292, -80.86029, 111.62399, CHNL_TYPE_EEG_SNSR },
	{ _T("FCZ"), -6.47705, 23.54965, 149.67178, CHNL_TYPE_EEG_SNSR },
	{ _T("CPZ"), -4.15268, -50.98053, 142.38602, CHNL_TYPE_EEG_SNSR },
	{ _T("CP3"), -69.87549, -42.55463, 108.77975, CHNL_TYPE_EEG_SNSR },
	{ _T("CP4"), 66.42838, -42.95868, 111.09009, CHNL_TYPE_EEG_SNSR },
	{ _T("FC3"), -61.40747, 24.53873, 149.67041, CHNL_TYPE_EEG_SNSR },
	{ _T("FC4"), 61.40747, 25.88272, 119.88113, CHNL_TYPE_EEG_SNSR },
	{ _T("TP7"), -81.17645, -27.42508, 40.16159, CHNL_TYPE_EEG_SNSR },
	{ _T("TP8"), 81.94855, -26.98288, 43.04276, CHNL_TYPE_EEG_SNSR },
	{ _T("OZ"), -1.63513, -99.88556, 35.24826, CHNL_TYPE_EEG_SNSR },
	{ _T("FT7"), -80.15945, 31.98151, 52.42661, CHNL_TYPE_EEG_SNSR },
	{ _T("FT8"), 78.01422, 30.46738, 54.50699, CHNL_TYPE_EEG_SNSR },
	{ _T("VEOG"), 30.92224, 93.5347, 38.8736, CHNL_TYPE_EOG_CH },
	{ _T("HEOG"), -30.92224, 93.5347, 38.8736, CHNL_TYPE_EOG_CH  }
};
ELCTD_POS_NAME_PXYZ EegPosNameXYZ81[] =
{
	{ _T("Fp1"), 30.9, 95, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("Fpz"), 0, 99.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("Fp2"), -30.9, 95, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("Nz"), 0, 92.7, -37.5, CHNL_TYPE_EEG_SNSR },
	{ _T("AF9"), 61.8, 66.3, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("AF7"), 61.5, 78.8, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("AF3"), 37.6, 88.5, 27.6, CHNL_TYPE_EEG_SNSR },
	{ _T("AFz"), 0, 93.4, 35.8, CHNL_TYPE_EEG_SNSR },
	{ _T("AF4"), -37.6, 88.5, 27.6, CHNL_TYPE_EEG_SNSR },
	{ _T("AF8"), -61.5, 78.8, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("AF10"), -61.8, 66.3, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("F9"), 74.2, 52, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("F7"), 80.9, 58.7, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("F5"), 72.9, 63.4, 25.9, CHNL_TYPE_EEG_SNSR },
	{ _T("F3"), 54.5, 67.3, 50, CHNL_TYPE_EEG_SNSR },
	{ _T("F1"), 28.7, 71, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("Fz"), 0, 71.9, 69.5, CHNL_TYPE_EEG_SNSR },
	{ _T("F2"), -28.7, 71, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("F4"), -54.5, 67.3, 50, CHNL_TYPE_EEG_SNSR },
	{ _T("F6"), -72.9, 63.4, 25.9, CHNL_TYPE_EEG_SNSR },
	{ _T("F8"), -80.9, 58.7, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("F10"), -74.2, 52, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("FT9"), 86.2, 28, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("FT7"), 95, 30.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("FC5"), 88.3, 33.9, 32.6, CHNL_TYPE_EEG_SNSR },
	{ _T("FC3"), 67.6, 36, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("FC1"), 37.5, 37.5, 84.8, CHNL_TYPE_EEG_SNSR },
	{ _T("FCz"), 0, 39.1, 92.1, CHNL_TYPE_EEG_SNSR },
	{ _T("FC2"), -37.5, 37.5, 84.8, CHNL_TYPE_EEG_SNSR },
	{ _T("FC4"), -67.6, 36, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("FC6"), -88.3, 33.9, 32.6, CHNL_TYPE_EEG_SNSR },
	{ _T("FT8"), -95, 30.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("FT10"), -86.2, 28, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("T9"), 90.6, 5.55E-15, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("T7"), 99.9, 6.12E-15, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("C5"), 93.4, 5.72E-15, 35.8, CHNL_TYPE_EEG_SNSR },
	{ _T("C3"), 71.9, 4.4E-15, 69.5, CHNL_TYPE_EEG_SNSR },
	{ _T("C1"), 39.1, 2.39E-15, 92.1, CHNL_TYPE_EEG_SNSR },
	{ _T("Cz"), -6.12E-15, 3.75E-31, 100, CHNL_TYPE_EEG_SNSR },
	{ _T("C2"), -39.1, 2.39E-15, 92.1, CHNL_TYPE_EEG_SNSR },
	{ _T("C4"), -71.9, 4.4E-15, 69.5, CHNL_TYPE_EEG_SNSR },
	{ _T("C6"), -93.4, 5.72E-15, 35.8, CHNL_TYPE_EEG_SNSR },
	{ _T("T8"), -99.9, 6.12E-15, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("T10"), -90.6, 5.55E-15, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("TP9"), 86.2, -28, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("TP7"), 95, -30.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("CP5"), 88.3, -33.9, 32.6, CHNL_TYPE_EEG_SNSR },
	{ _T("CP3"), 67.6, -36, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("CP1"), 37.5, -37.5, 84.8, CHNL_TYPE_EEG_SNSR },
	{ _T("CPz"), -4.79E-15, -39.1, 92.1, CHNL_TYPE_EEG_SNSR },
	{ _T("CP2"), -37.5, -37.5, 84.8, CHNL_TYPE_EEG_SNSR },
	{ _T("CP4"), -67.6, -36, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("CP6"), -88.3, -33.9, 32.6, CHNL_TYPE_EEG_SNSR },
	{ _T("TP8"), -95, -30.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("TP10"), -86.2, -28, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("P9"), 73.3, -53.3, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("P7"), 80.9, -58.7, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("P5"), 72.9, -63.4, 25.9, CHNL_TYPE_EEG_SNSR },
	{ _T("P3"), 54.5, -67.3, 50, CHNL_TYPE_EEG_SNSR },
	{ _T("P1"), 28.7, -71, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("Pz"), -8.81E-15, -71.9, 69.5, CHNL_TYPE_EEG_SNSR },
	{ _T("P2"), -28.7, -71, 64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("P4"), -54.5, -67.3, 50, CHNL_TYPE_EEG_SNSR },
	{ _T("P6"), -72.9, -63.4, 25.9, CHNL_TYPE_EEG_SNSR },
	{ _T("P8"), -80.9, -58.7, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("P10"), -73.3, -53.3, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("PO9"), 53.3, -73.3, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("PO7"), 58.7, -80.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("PO3"), 37.6, -88.5, 27.6, CHNL_TYPE_EEG_SNSR },
	{ _T("POz"), -1.14E-14, -93.4, 35.8, CHNL_TYPE_EEG_SNSR },
	{ _T("PO4"), -37.6, -88.5, 27.6, CHNL_TYPE_EEG_SNSR },
	{ _T("PO8"), -58.7, -80.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("PO10"), -53.3, -73.3, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("O1"), 30.9, -95, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("Oz"), -1.22E-14, -99.9, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("O2"), -30.9, -95, -3.49, CHNL_TYPE_EEG_SNSR },
	{ _T("O9"), 28, -86.2, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("O10"), -28, -86.2, -42.3, CHNL_TYPE_EEG_SNSR },
	{ _T("CB1"), 54.2, -54.2, -64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("CB2"), -54.2, -54.2, -64.3, CHNL_TYPE_EEG_SNSR },
	{ _T("Iz"), -1.11E-14, -90.6, -42.3, CHNL_TYPE_EEG_SNSR  }

};

CEEGelectrode::CEEGelectrode(void)
	: m_bSetName(false)
	, m_bSetLocation(false)
	, m_nElectrodeType(CHNL_TYPE_EEG_SNSR)
	, m_nChannelType(CHNL_TYPE_EEG_SNSR)
	, m_sReferenceName(_T("Electrode"))
{
	m_nGeomType = GEOM_EEG_ELTD;

	for(int i=0; i < 4; i++){
		this->m_dPos4[i] = 0;
		this->m_dOrn4[i] = 0;
		m_dLocalSphere4[i] = 0;
	}
	m_dEEGImpedance = 1.0;
	m_nPin = 0;
	this->m_sGivenName = ELECTRODE_NAME_DEFAULT;
	this->m_sHardwareName = ELECTRODE_NAME_DEFAULT;

	m_dTheta = 0;
	m_dPhi = 90;

	m_nIeegGridStripID = 0;
	m_nSeegProbeID = 0;
	m_nConnectID = 0;

}

CEEGelectrode::CEEGelectrode(CString name, double theta, double phi)
{
	CEEGelectrode();
	m_sHardwareName = m_sGivenName = name;
	m_dTheta = theta;
	m_dPhi = phi;


}
CEEGelectrode::~CEEGelectrode(void)
{
}

int CEEGelectrode::getElectrodePositionD(double& x, double& y, double& z)
{
	x = m_dPos4[0];
	y = m_dPos4[1];
	z = m_dPos4[2];

	return true;
}


int CEEGelectrode::flatten3Dto2D(double dX, double dY, double dZ, double& dX2d, double& dY2d)
{
	//#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923
#define M_PI   3.14159265358979323846

	double	r, r2, theta, phi;
	r2 = (dX *dX) + (dY*dY);
	r = sqrt(r2 + dZ*dZ);

	if (r2 >= r*r){
		phi = M_PI_2;//M_PI_2      1.57079632679489661923
	} else if (dZ >= 0){
		phi = asin(sqrt(r2) / r);
	} else{
		phi = M_PI - asin(sqrt(r2) / r);
	}

	if (!(dY || dX)){
		theta = 0.0;
	} else{
		theta = atan2(dY, dX);
	}

	const  double NormCoef = M_PI_2 * 1.2;
	//double* p2d = new double[2];
	dX2d = phi * cos(theta) / NormCoef;
	dY2d = phi * sin(theta) / NormCoef;

	//PPoint unWrapedPoint(x);

	return true;
}


int CEEGelectrode::findPos32()
{
	CString sName, sStd;
	sName = m_sGivenName; 
	sName.MakeLower();
	for (int i = 0; i < 32; i++){
		sStd = EegPosNameXYZ32[i].sName;
		sStd.MakeLower();
		if (-1 != sName.Find(sStd)){
			m_dPos4[0] = EegPosNameXYZ32[i].dPosX;
			m_dPos4[1] = EegPosNameXYZ32[i].dPosY;
			m_dPos4[2] = EegPosNameXYZ32[i].dPosZ;
			m_nElectrodeType = EegPosNameXYZ_ME[i].nChnlType;
			m_bSetLocation = true;
			return 	i;
 		}
	}

	return -1;
}
 
int CEEGelectrode::findPos81()
{
	CString sName, sStd;
	sName = m_sGivenName;
	sName.MakeLower();
	for (int i = 0; i < 32; i++){
		sStd = EegPosNameXYZ81[i].sName;
		sStd.MakeLower();
		if (-1 != sName.Find(sStd)){
			m_dPos4[0] = EegPosNameXYZ32[i].dPosX;
			m_dPos4[1] = EegPosNameXYZ32[i].dPosY;
			m_dPos4[2] = EegPosNameXYZ32[i].dPosZ;
			m_nElectrodeType = EegPosNameXYZ_ME[i].nChnlType;
			m_bSetLocation = true;

			return 	i;
 		}
	}

	return -1;
}

int CEEGelectrode::findPosMe()
{
	CString sName, sStd;
	sName = m_sGivenName;
	sName.MakeLower();
	for (int i = 0; i < EEG_POS_NAMEXYZ_ME; i++){
		sStd = EegPosNameXYZ_ME[i].sName;
		sStd.MakeLower();
		if (-1 != sName.Find(sStd)){
			m_dPos4[0] = EegPosNameXYZ_ME[i].dPosX;
			m_dPos4[1] = EegPosNameXYZ_ME[i].dPosY;
			m_dPos4[2] = EegPosNameXYZ_ME[i].dPosZ;
			m_nElectrodeType = EegPosNameXYZ_ME[i].nChnlType;
			m_bSetLocation = true;

			return 	i;
		}
	}

	return -1;
}
 
int CEEGelectrode::findPosEasyCap74()
{
	CString sName, sStd;
	sName = m_sGivenName;
	sName.MakeLower();
	for (int i = 0; i < EASY_CAP_ELECTRODE74; i++){
		sStd = EasyCapElectrode74[i].sName;
		sStd.MakeLower();
		if (-1 != sName.Find(sStd)){
			m_dPos4[0] = EasyCapElectrode74[i].dPosX;
			m_dPos4[1] = EasyCapElectrode74[i].dPosY;
			m_dPos4[2] = EasyCapElectrode74[i].dPosZ;
			m_nElectrodeType = EasyCapElectrode74[i].nChnlType;
			m_bSetLocation = true;

			return 	i;
		}
	}

	return -1;
}


int CEEGelectrode::findPosReadPea(CPtrArray* pE)
{
	if (!pE) return false;

	CString sName, sStd;
	sName = m_sGivenName;
	sName.MakeLower();

	int nTotal = pE->GetSize();

	for (int i = 0; i < nTotal; i++){
		ELCTD_POS_NAME_PXYZ* pee = (ELCTD_POS_NAME_PXYZ*)pE->GetAt(i);
		if (!pee) continue;

		sStd = pee->sName;
		sStd.MakeLower();
		if (-1 != sName.Find(sStd)){
			m_dPos4[0] = pee->dPosX;
			m_dPos4[1] = pee->dPosY;
			m_dPos4[2] = pee->dPosZ;
			m_nElectrodeType = pee->nChnlType;
			m_bSetLocation = true;

			return i;
		}
	}

	return -1;
}


int CEEGelectrode::findAll()
{
	if (-1 == findPosEasyCap74()){
		if (-1 == findPosMe()){
			if (-1 == findPos32()){
				if (-1 == findPos81()){
					return -1;
				}
			}
		}
	}

	return 1;
}


int CEEGelectrode::setPosDiir(double* pLoci, double* pDir)
{
	int nR = 0;

	if (pLoci){
		this->m_dPos4[0] = pLoci[0];
		this->m_dPos4[1] = pLoci[1];
		this->m_dPos4[2] = pLoci[2];
		nR++;
	}
	if (pDir){
		this->m_dOrn4[0] = pDir[0];
		this->m_dOrn4[1] = pDir[1];
		this->m_dOrn4[2] = pDir[2];
		nR++;
	}

	return nR;
}


int CEEGelectrode::cleanContacts()
{
	return 0;
}


int CEEGelectrode::setAcqElcParam(ELCTD_POS_NAME_PXYZ* pElc)
{

	ASSERT(pElc);

	m_sGivenName =m_sHardwareName = pElc->sName;

	m_dPos4[0] = pElc->dPosX;
	m_dPos4[1] = pElc->dPosY;
	m_dPos4[2] = pElc->dPosZ;

	return true;
}
