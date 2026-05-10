#pragma once
#include "DigitData2Receiver2Center.h"

class AFX_EXT_CLASS CDigitData3ReceiverFloat : public CDigitData2Receiver2Center  
{
public:
	CDigitData3ReceiverFloat();
	virtual ~CDigitData3ReceiverFloat();

public:
	int processAllRawData2FiducialCnt(void);
	int updateRawFiduialData2AlignCenterRaw(void);
	int updateAllDigitData2alignCenter();
	int updateFiducialData2alignCenter(void);

protected:
	int processFiducialRawdata2FiducialPts(void);
	int processTrackRawdata2trakPt(void);
	int processSensorRawdata2sensorPts(void);
	int processShapeRawdata2ShapePts(void);
};
 