#pragma once


//hardware id;
#define ACQ_HARDWARE_NON 0
#define ACQ_HARDWARE_CTF 1
#define ACQ_HARDWARE_NMG 10	  //Neuromag
#define ACQ_HARDWARE_BTI 20	  //Neuromag
#define ACQ_HARDWARE_CDMG 100	  //Neuromag
#define ACQ_HARDWARE_NTP 1000

#define MAX_TRIG_BINS 8

typedef enum{
	FCT_CLASSERROR, 
	FCT_BUTTERWORTH 
}OnlineFileterClass;

typedef enum {
	FT_TYPERROR, 
	FT_LOWPASS, 
	FT_HIGHPASS, 
	FT_NOTCH 
}OnlineFileterType;

typedef struct{
	int	fClass;
	int	fType;
	double freq;
	int numParam;
	double*	params;
}OnlineFilter;

class  AFX_EXT_CLASS CMEGRecordInfo
{
public:
	CMEGRecordInfo(void);
	~CMEGRecordInfo(void);

protected:

public:

	__int64	m_nSamples;
	__int64	m_nPreTrigPts;
	double	m_dSampleRate;
	double	m_dEpoch_time; //time is microsecds; //trial duration?
	__int64 m_nStartTimeOffset; //computer raw time;
	__int64 m_nNumRecord;       //number of recording; each trial (file) may be recorded more times?
	__int64 m_nRecordDuration;  //duration for each recording;
	__int64 m_nFileDuration;    //entire file duration = m_nRecordDuration*m_nNumRecord

	//for de-sampling, we keep backup copy of the smaple, pre-trigPts and sample rate;
	__int64	m_nBkSamples;	  //this is determined during data input, should not be changed;
	__int64	m_nBkPreTrigPts;  //this is determined during data input, should not be changed;
	double	m_dBkSamplRate;	  //this is determined during data input, should not be changed;

 	BOOL m_bAntiAliasLpFtMvAv;
	__int64 m_nResampleFactor;		 //decimal

	//trigger;
	int		m_nTrigger_mode;
	int     m_nTotalTrigBins;
	DWORD m_dwPrimaryTrigger;
	DWORD m_dwTrigPolarityMask;
	DWORD m_dwSecondaryTrigger[MAX_TRIG_BINS];

	int    m_nTrigChnl;        /* Trigger channel                         */
	float m_fTrigISI;          /* Interstimulus interval (INT trigger)    */
	float m_fTrigMin;          /* Min trigger out voltage (start of pulse)*/
	float m_fTrigMax;          /* Max trigger out voltage (during pulse)  */
	int  m_nTrigPulsDuration;  /* Duration of trigger out pulse           */
	short m_nPortAddress; 	   /* Port address for external triggering    */

	__int64 m_nTotalTrigs;  //or events;

	//basic information;
	int		m_nTrials;
	int 	m_nTrials_done;
	int 	m_nTrials_display;
	BOOL	m_bSave_trials;
	int     m_nAvgdTrials;			//moved from the general parts, trials for averaging;
	int     m_nAvgdValue;	        //trigger value for averaging;


	int		m_nChannels;

	//on-line filtering;
	double	m_dFrequency;
	double m_fFilterNotchWidth;
	double m_fFilterNotchCenter;
	double m_fFilterHighPass;
	double m_fFilterLowPass;
	CPtrArray  m_OnlineFilter;//OnlineFilter

	//Acq information;
	BOOL 	m_bAccept_reject_Flag;
	int 	m_nRun_time_display;
	BOOL	m_bZero_Head_Flag;
	BOOL	m_bArtifact_mode;
	CString	m_sAppName;
	CString	m_sDataOrigin;
	CString	m_sDataDescription;
	CString m_sRecordDate;	        
	CString m_sRecordTime;	        
 	CString m_sRun_name;   //admincode?	label;
	CString m_sRun_title;
	CString m_sInstruments;		   //equipment;
	CString m_sCollect_descriptor;
	CString m_sSubjectID;
	CString m_sOperator;	 //technician?
	CString	m_sSensorFileName;
	int m_nRunDescriptLength;
	CString m_sRun_descriptor;	 //recording additional description;
	int m_nAcqHwID;

	//patient information;
	CString m_sPATIENT_INFO;//Patient information group header or comments.
	CString m_sPATIENT_UID; //Automatically generated DICOM unique patient identifier (UID).
	CString m_sPATIENT_NAME_FIRST; //The first n ame of the patient .
	CString m_sPATIENT_NAME_MIDDLE;//The middle name of the patient.
	CString m_sPATIENT_NAME_LAST; //The last name of the patient.
	CString m_sPATIENT_ID;// The patient’s identification reference.
	CString m_sPATIENT_BIRTHDATE;//The patient’s birthdate (yyyymmdd).
	int m_nPATIENT_SEX; //The patient’s gender:0=Male1=Female2=Other
	CString m_sPATIENT_PACS_NAME; //The patient’s name in the hospital’s PACS system.
	CString m_sPATIENT_PACS_UID; //The patient’s identifier in the hospital’s PACS system
	CString m_sPATIENT_INSTITUTE; //The institute associated with the patient.

	//procedure information
	CString m_sPROCEDURE_INFO; //Procedure information group header.
	int m_nPROCEDURE_VERSION; //Procedure version (currently 1).
	CString m_sPROCEDURE_UID; //Unique performed procedure identification number.
	CString m_sPROCEDURE_ACCESSIONNUMBER; //The assigned procedure accession number .
	CString m_sPROCEDURE_TITLE;//The procedure title (currently a copy of the procedure accession number).
	CString m_sPROCEDURE_SITE; //Site identifier where the procedure was performed.
	int  m_nPROCEDURE_STATUS; //Procedure status:?1=Open?2=Closed
	int  m_nPROCEDURE_TYPE; //Procedure type:?1=Clinical?2=Research?3=Unknown
	CString m_sPROCEDURE_STARTEDDATETIME; //Date and time the performed procedure was started.
	CString m_sPROCEDURE_CLOSEDDATETIME; //Date and time the performed procedure was closed.
	CString m_sPROCEDURE_COMMENTS; //User-entered procedure comments.
	CString m_sPROCEDURE_LOCATION; //Location of the procedures files in the file system.
	int  m_sPROCEDURE_ISINDB; //Indicates whether the dataset is in the database:?0=No?1=Yes

	//database information
	CString m_sDATASET_INFO; //Dataset information group header.
	int  m_nDATASET_VERSION; //Dataset version number.
	CString m_sDATASET_UID; //Automatically generated DICOM unique dataset identifier.
	CString m_sDATASET_PATIENTUID; //Automatically generated DICOM unique patient identifier (should be the same as CString m_sPATIENT_UID).
	CString m_sDATASET_PROCEDUREUID; //Unique performed procedure identifier (should be the same as _PROCEDURE_UID).
	CString m_sDATASET_STATUS; //Dataset status:?Not reviewed?Accepted?Rejected?Unknown
	CString m_sDATASET_RPFILE; //The name of the recording protocol used to record the data.
	CString m_sDATASET_PROCSTEPTITLE; //The procedure title.
	CString m_sDATASET_PROCSTEPPROTOCOL; //The name of the defined procedure (study).
	CString m_sDATASET_PROCSTEPDESCRIPTION; //Defined procedure description.
	CString m_sDATASET_COLLECTIONDATETIME; //Collection date and time of original data. (This value is carried through to all processed data.)
	CString m_sDATASET_COLLECTIONSOFTWARE; //The name and version of the recording program. (This value is carried through to all processed data.)
	CString m_sDATASET_CREATORDATETIME; //Creation date and time.
	CString m_sDATASET_CREATORSOFTWARE; //Creation application and version.
	CString m_sDATASET_KEYWORDS; //Keywords entered by user.
	CString m_sDATASET_COMMENTS; //Comments entered by user.
	CString m_sDATASET_OPERATORNAME; //Operator name entered during the recording.
	CString m_sDATASET_LASTMODIFIEDDATETIME; //Last modified date and time.

	int m_bDATASET_NOMINALHCPOSITIONS; //Head position:?0=Real (measured)?1=Nominal
	CString m_sDATASET_COEFSFILENAME; //Name of balancing coefficients file.
	CString m_sDATASET_SENSORSFILENAME; //Name of sensor description file.
	CString m_sDATASET_SYSTEM; //System type name.
	CString m_sDATASET_SYSTEMTYPE; //System type:?cMEG?fMEG
	double m_dDATASET_LOWERBANDWIDTH; //Lower limit of bandwidth of data (Hz).
	double m_dDATASET_UPPERBANDWIDTH; //Upper limit of bandwidth of data (Hz).
	int  m_bDATASET_ISINDB; //Indicates whether the dataset is in the database:?0=No?1=Yes
	/*
	?0=None
	?1=Before only
	?2=After only
	?3=Before and after
	?4=Between trials
	?5=Continuous
	?-1=Unknown */
	int m_nDATASET_HZ_MODE; //Head localization mode:
	double m_sDATASET_MOTIONTOLERANCE; //Excessive head motion threshold.
	double  m_dDATASET_MAXHEADMOTION; //Maximum head motion during measurement.
	unsigned short m_nDATASET_MAXHEADMOTIONTRIAL; //Trial containing the maximum head motion.
	CString m_sDATASET_MAXHEADMOTIONCOIL; //Head localization coil with maximum head motion.

	//clinical hospital informaiton; (Neuroscan
	CString m_sDoctor2ReadWave;  //EEGer or doctor who read the data;
	CString m_sDoctor2Referral;  //clinical refereal ID
	CString m_sHospital;

	CString m_sHand;
	CString m_sSex;
	CString m_sMedication;	//any medication;
	CString m_sWakeStatus; //sleep, wake?
	int     m_nPatientAge;

	//group data only
	float m_fGrpMeanAge;
	float m_fGrpStdev;
	int   m_nGrpNumber;

	double  m_dScale; 	/* scale factor for calibration            */
	double  m_dAmpSensitivity;  /* External Amplifier gain                 */
	
	//neuromag
	int m_nPATIENTID;
	int m_nHand;
	double m_dWeight;
	double m_dHight;
	double m_dTmin;	    /**< Time scale (s) */
	double m_dTmax;	    /**< Time scale (s) */

	//BTI (4D)
	float   m_fSystem_fixed_gain;
	float   m_fVolts_per_bit;
	short   m_nTotal_sensors;
	short   m_nTotal_user_blocks;
	short   m_nNext_derived_channel_number;
	long    m_nTotal_events;
	long    m_nTotal_fixed_events;

	//power-line frequency in Hz: 60 50   //202002 add
	double m_dPowerLineFreq;


public:
 	__int64 getRecordedDataSizeByte(void);
	int setFilterParameters(int nTotal, double* pParams);
	int clearFilterInfo(void);
	int getTrials(void);
	int setTrial(int nTrial);
	int setTrials4Avrg(int nTrials4Avrg);
};
 