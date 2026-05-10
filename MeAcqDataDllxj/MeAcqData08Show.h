#pragma once
#include "MeAcqData06Classify.h"
class AFX_EXT_CLASS CMeAcqData08Show : public CMeAcqData06Classify {
public:
	CMeAcqData08Show();
	~CMeAcqData08Show();
protected:
	int getShowVirtChnl(void);
	int setShowVirtChnl(bool bShowVirtChnl);


public:
	//CMeAcqTrialxj* getCurrentTrialPt();
	CString getLongestChannelName();
	int setShowGroup4WordTrial(CString sMW, int nTrial, bool bAll);
	int setShowGroup4WordEeg(CString sMW, int nID);
	int viewerAdd(CWnd* pViewer);
	int viewerRemove(CWnd* pViewer, bool bAll);
	int viewerInvalidate(bool bErase, CWnd* pViewer, bool bAll);

	double getShowZoomChnlRecord(int nID);
	double getShowZoomChnlMonit(int nID);

 	int setShowZoomChnlRecord(int nID, double fGain);
	int setShowZoomChnlMonitor(int nID, double fGain);

	double getShowZoomMEGSensor() const;
	double getShowZoomMEGRef(void);
	double getShowZoomTrig();
	double getShowZoomEEGRef(void);
	double getShowZoomEEGSensor(void);
	double getShowZoomOthers(void);
	int setShowZoomMEGSensor(double fGain);
	int setShowZoomMEGRef(double fGain);
	int setShowZoomTrig(double fTG);
	int setShowZoomEEGSensor(double fGain);
	int setShowZoomEEGRef(double fGain);
	int setShowZoomOthers(double fGain);

	double getShowTimeScaleX(void);
	int setShowTimeScaleX(double dTimeScale);

	int set2DSensorColorBrush(CDC* pDC, CBrush* pBrush, const double v);
	int set2DSensorColorPen(CDC* pDC, CPen* pPen, const double v);

	int set2DElectrodeColorBrush(CDC* pDC, CBrush* pBrush, const double v);
	int set2DElectrodeColorPen(CDC* pDC, CPen* pPen, const double v);

	int setShowGroup4Word(CString sMW);
	int setShowChannelType(int nChnlType, int bShowRef);
	int setShowMEGMeasureChannel(void);
	//int setChnlShow_PhycVirt(int nChnl, bool bShow);
	bool getChnlShow_PhycVirt(int nChnl);

	double* getRecordTrlChnlDataWave(int nChnl, bool bShowOnly);
	double* getMonitTrlChnlDataWave(int nChnl, bool bShowOnly);

	CString getChnlNameRecord(int nChnl, bool bShowOnly);
	CString getChnlNameMonit(int nChnl, bool bShowOnly);
	int setMEGSensorShow(bool bShow, int nChannel);

	int zoomAllChnlShow(double dZoom); //zoom in/out all channels;
	double getShowZoomUsed();

};

