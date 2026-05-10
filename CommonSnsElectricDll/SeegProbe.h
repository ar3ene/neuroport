#pragma once

#define SEEGPROBE_USER_DEFINED_1  0 //8	  //0.8mm, inter-connect 3.5 mm
#define SEEGPROBE_HUAKEHENSHEN_8  1 //8	  //0.8mm, inter-connect 3.5 mm
#define SEEGPROBE_HUAKEHENSHEN_10 2 //10  //0.8mm, inter-connect 3.5 mm
#define SEEGPROBE_HUAKEHENSHEN_12 3 //12  //0.8mm, inter-connect 3.5 mm
#define SEEGPROBE_HUAKEHENSHEN_16 4 //16  //0.8mm, inter-connect 3.5 mm
 
#define SEEGPROBE_PMT2102_08_91R   5 //8,  //0.8mm, inter-connect 3.33 mm, recording depth 26.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_08_94P   6 //8,  //0.8mm, inter-connect 3.33 mm, recording depth 26.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_10_91R   7 //10,  //0.8mm, inter-connect 3.2 mm, recording depth 32.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_10_94P   8 //10,  //0.8mm, inter-connect 3.2 mm, recording depth 32.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_12_91R   9 //12,  //0.8mm, inter-connect 3.3 mm, recording depth 40.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_12_94P   10 //12,  //0.8mm, inter-connect 3.3 mm, recording depth 40.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_14_91R   11 //14,  //0.8mm, inter-connect 3.39 mm, recording depth 47.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_14_94P   12 //14,  //0.8mm, inter-connect 3.39 mm, recording depth 47.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_91R   13 //16,  //0.8mm, inter-connect 3.41 mm, recording depth 54.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_92R   14 //16,  //0.8mm, inter-connect 3.84 mm, recording depth 61.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_93R   15 //16,  //0.8mm, inter-connect 4.28 mm, recording depth 68.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_94P   16 //16,  //0.8mm, inter-connect 3.41 mm, recording depth 54.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_95P   17 //16,  //0.8mm, inter-connect 3.84 mm, recording depth 61.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_96P   18 //16,  //0.8mm, inter-connect 4.28 mm, recording depth 68.5, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_97P   19 //16,  //0.8mm, inter-connect 5.0 mm, recording depth 80, 2.4 mm drill bit
#define SEEGPROBE_PMT2102_16_98P   20 //16,  //0.8mm, inter-connect 5.63 mm, recording depth 90, 2.4 mm drill bit

#define CONTACT_DISTANCE_MIN   0.0000000001 

typedef struct SEEG_CONTACT {
	int nProbID;
 	int nChnlID;	//jing
	double   dPos4[4];

	//for sanit check;
	CString sCntctName;
	CString sChnlName;

	int nListID;

	SEEG_CONTACT(){
		reset();
	}

	int reset(){
  		nProbID = -1;
		nChnlID = -1;
		for (int i = 0; i < 3; i++){
			dPos4[i] = 1.0;
		}
		dPos4[3] = 3.0;
		sCntctName.Empty();
		sChnlName.Empty();

		nListID = -1;
		return true;
	}

} SEEG_CONTACTN;

class AFX_EXT_CLASS CSeegProbe
{
public:
	CSeegProbe();
	~CSeegProbe();
public:
	double m_dMadeDiameter;
	double m_dMadeInterConnect;
	double m_dMadeContactSz;
	double m_dMadeLengthWork;
	double m_dMadeLengthImplant;
	double m_dMadeLengthTotal;

	double m_pdBase4[4];	//x, y,z and w (size);
	double m_pdTip4[4];	//x, y,z and w (size); 
	double m_pdExt4[4];	//x, y,z and w (size); 
	double m_pdDir4[4];	//direction or orientation 
	double m_dExtendPcnt;  //the extension from the tip for estimation (%);

	int m_nContactCrnt;
	CPtrArray m_paContacts;

 	int m_nSeegProbeMode;
	int m_bSetSeegProbeBase;
	int m_bSetSeegProbeTip;
	int m_bCalculateSeegProbeContacts;

	BOOL m_bShowProbe;
	int m_nShowProbeSize2D;
	COLORREF m_cProbeColor;
 
	BOOL m_bShowContact;
	COLORREF m_cContactColor;
	double m_dShowContactSize3D;
	int		m_nShowContactSize2D;
 	int m_nContactPenSize;

	CString m_sName;
	CString m_sNote;

	int m_nListID;
public:
	int setupProbeColor();
	int setupContactColor();
	int setProbeMode(int nMode);
	int cleanContacts();
	int computeContactPos();
	int computeExtend();
	int extendTip2Dist(double dDist, double* pPt4);
	int extendBas2Dist(double dDist, double* pPt4);
	int lerpByDistance(double* pA, double* pB, double dX, double* pC);
	SEEG_CONTACT* getContact(int nID);
	int setUserContact(int nContacts, double dInterContactDist);
};

//int m_nContactTotal;
//CDWordArray m_pwCrntSeegContactChnlID;

