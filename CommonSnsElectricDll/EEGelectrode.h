#pragma once
#include "Geomxj.h"


#define ELECTRODE_POSITION_TYPE_ME56   0
#define ELECTRODE_POSITION_TYPE_EC74   1
//
// Language ID structure
//
//typedef struct ELCTD_POS_NAME_PXYZ{
//	CString  sName;
//	double   dPosX;
//	double   dPosY;
//	double   dPosZ;
//	int      nChnlType;	//jing
//} ELCTD_POS_NAME_PXYZ;//*pELCTD_POS_NAME_PXYZ

#define NO_ELECTRODE_NAME  _T("None")
#define ELECTRODE_NAME_DEFAULT  _T("Electrode")

class  AFX_EXT_CLASS CEEGelectrode : public CGeomxj
{
public:
	CEEGelectrode(void);
	CEEGelectrode(CString name, double theta, double phi);//neuromore...
	~CEEGelectrode(void);

public:
	CString m_sHardwareName;
	CString m_sGivenName;

	CString m_sReferenceName;

	//electrode position;
	double m_dPos4[4];
	double m_dOrn4[4];
	double m_dLocalSphere4[4];

	double m_dEEGImpedance; // 
	int m_nPin;
	int m_nElectrodeType;
	int m_nChannelType;		 //for sanity check;

	int m_bSetName;
	int m_bSetLocation;

	//from neuromore
	double m_dTheta;
	double m_dPhi;

	//for intracranial EEG
	int m_nIeegGridStripID;

	//for stereo EEG
	int m_nSeegProbeID;
	int m_nConnectID;

public:
	int getElectrodePositionD(double& x, double& y, double& z);
	int flatten3Dto2D(double dX, double dY, double dZ, double& dX2d, double& dY2d);
	int findPos32();
	int findPos81();
	int findPosMe();
	int findPosEasyCap74();
	int findPosReadPea(CPtrArray* pE);
	int findAll();
	int setPosDiir(double* pLoci, double* pDir);
	int cleanContacts();
	int setAcqElcParam(ELCTD_POS_NAME_PXYZ* pElc);
};


//// 'ELECTRODE' -- the PHYSICAL EEG electrode data
//typedef struct {
//	double		position[3];	// electrode position in headframe
//	double		gain;		// sensitivity (Volts/Volt)
//	short		RefNumber;	// reference channel number (from a/d list)
//} ELECTRODE;
//
//protected:
//	friend class CNeuromagLoadEvok;
//	friend class CNeuromagLoadEvokxj;
//	friend class CCTF2006MEGRead6EEG_VC;
//	friend class CMDTrialxj;
//	friend class CMDTrial0SensorInfo;
//	friend class CMDChannel9File;
//	friend class CForwardChnlEegxj;
//	friend class CMeDataForward;
//	friend class CMeDataForward02PreFwdProcess;
//	friend class CMeDataForward03PostFwdProcess;
//	friend class CEegForward03Snsr01Bpo;
//	friend class CEegForward06Dewar01MeaSns;
//	friend class CEegForward03Snsr02LfAxl;
//	friend class CNeuroscanEegBasicxj;
//	friend class CBrainVision02Data;
//
//	friend class CDlgEegChannelManager;
//	friend class CDlgEegElectrodeSetup;
//	friend class CListElectrode;
//	friend class CBiomag4DRead06ChnlData;