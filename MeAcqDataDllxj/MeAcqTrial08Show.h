#pragma once
#include "MeAcqTrial06SEEGIeeg.h"
class AFX_EXT_CLASS CMeAcqTrial08Show : public CMeAcqTrial06SEEGIeeg
{
public:
	CMeAcqTrial08Show();
	~CMeAcqTrial08Show();
public:
	int projectMegMeasureSns3Dto2Dstd(double m_fCntMapScale, bool bRecalculateCoilDim = true);
	int projectMegMeasureSns3Dto2Dpro(int nTotalChnlParam, int* pnGoodChnl);
	int projectMegCart3DCoilTo2DPlanVsm(void);
	int scanMegMeasureSns2Dsz(double dSize);
	bool isMegSnsr2dPlaneDone(void);
	double getRadius1stCoilMaxMeg(bool bRecalculateCoilDim);

	int projectEegMeasureElectrode3Dto2Dstd(double m_fCntMapScale, bool bRecalculateCoilDim = true);
	int projectEegMeasureSns3Dto2Dpro(int nTotalChnlParam, int* pnGoodChnl);
	int projectEegCart3DCoilTo2DPlanVsm(void);
	int scanEegMeasureSns2Dsz(double dSize);
	bool isEegElectrod2dPlaneDone(void);
	double getRadiusElectrodeMaxEeg(bool bRecalculateCoilDim);

	int getChnlLoci_PhycVirt(int nChnl, bool bMegMeas, int nCoil, double* pLoci, double* pDir);

	int codeSnsLocation2Name(void);
	int neuromagNum2name(void);
};

