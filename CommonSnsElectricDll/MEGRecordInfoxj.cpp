#include "stdafx.h"
#include "megrecordinfoxj.h"

CMEGRecordInfoxj::CMEGRecordInfoxj(void)
{

}

CMEGRecordInfoxj::~CMEGRecordInfoxj(void)
{
}


CMEGRecordInfoxj& CMEGRecordInfoxj::operator=(CMEGRecordInfoxj& ri)
{
	this->m_nSamples = ri.m_nSamples;
	this->m_nPreTrigPts = ri.m_nPreTrigPts;
	this->m_dSampleRate = ri.m_dSampleRate;
	this->m_dEpoch_time = ri.m_dEpoch_time;
	this->m_nChannels = ri.m_nChannels;
	this->m_nTrials = ri.m_nTrials;
	this->m_nTrials_done = ri.m_nTrials_done;
	this->m_nTrials_display = ri.m_nTrials_display;

	//for de-sampling, we keep backup copy of the smaple, pre-trigPts and sample rate;
	this->m_nBkSamples = ri.m_nBkSamples;	  //this is determined during data input, should not be changed;
	this->m_nBkPreTrigPts = ri.m_nBkPreTrigPts;  //this is determined during data input, should not be changed;
	this->m_dBkSamplRate = ri.m_dBkSamplRate;	  //this is determined during data input, should not be changed;
	this->m_bAntiAliasLpFtMvAv = ri.m_bAntiAliasLpFtMvAv;
	this->m_nResampleFactor = ri.m_nResampleFactor;		 //decimal


	this->m_nAvgdTrials = ri.m_nAvgdTrials;			//moved from the general parts, trials for averaging;
	this->m_nAvgdValue = ri.m_nAvgdValue;	        //trigger value for averaging;
	this->m_bSave_trials = ri.m_bSave_trials;
	this->m_nTrigger_mode = ri.m_nTrigger_mode;
	this->m_dwPrimaryTrigger = ri.m_dwPrimaryTrigger;
	this->m_dwTrigPolarityMask = ri.m_dwTrigPolarityMask;
	for (int t = 0; t < MAX_TRIG_BINS; t++) {
		this->m_dwSecondaryTrigger[t] = ri.m_dwSecondaryTrigger[t];
	}
	this->m_nTotalTrigBins = ri.m_nTotalTrigBins;
	this->m_bAccept_reject_Flag = ri.m_bAccept_reject_Flag;
	this->m_nRun_time_display = ri.m_nRun_time_display;
	this->m_bZero_Head_Flag = ri.m_bZero_Head_Flag;
	this->m_bArtifact_mode = ri.m_bArtifact_mode;

	this->m_sAppName = ri.m_sAppName;
	this->m_sDataOrigin = ri.m_sDataOrigin;
	this->m_sDataDescription = ri.m_sDataDescription;
	this->m_sRecordTime = ri.m_sRecordTime;
	this->m_sRecordDate = ri.m_sRecordDate;

	this->m_sRun_name = ri.m_sRun_name;
	this->m_sRun_title = ri.m_sRun_title;
	this->m_sInstruments = ri.m_sInstruments;
	this->m_sCollect_descriptor = ri.m_sCollect_descriptor;
	this->m_sOperator = ri.m_sOperator;
	this->m_sSensorFileName = ri.m_sSensorFileName;
	this->m_nRunDescriptLength = ri.m_nRunDescriptLength;
	this->m_sRun_descriptor = ri.m_sRun_descriptor;
	this->m_nAcqHwID = ri.m_nAcqHwID;

	this->clearFilterInfo();
	//this->m_dFrequency= ri.m_dFrequency;
	//this->m_nClassType= ri.m_nClassType;
	//this->m_nFiltType= ri.m_nFiltType;
	//this->m_nTotalFilter= ri.m_nTotalFilter;//parameters;
	//int nT = ri.m_waFilterParNum.GetSize();
	//for(int i=0; i < nT; i++){
	//	int nParam = ri.m_waFilterParNum.GetAt(i);
	//	double* pP = new double[nParam];
	//	if(pP){
	//		double* pPri = (double*) ri.m_paFilterParam.GetAt(i);
	//		for(int p=0; p < nParam; p++){
	//			pP[p] = pPri[p];
	//		}
	//		this->m_waFilterParNum.Add(nParam);
	//		this->m_paFilterParam.Add(pP);
	//	}
	//}

	//for back compatible only;
	this->m_fFilterNotchWidth = ri.m_fFilterNotchWidth;
	this->m_fFilterNotchCenter = ri.m_fFilterNotchCenter;
	this->m_fFilterHighPass = ri.m_fFilterHighPass;
	this->m_fFilterLowPass = ri.m_fFilterLowPass;

	m_sPATIENT_INFO = ri.m_sPATIENT_INFO;//Patient information group header.
	m_sPATIENT_UID = ri.m_sPATIENT_UID; //Automatically generated DICOM unique patient identifier (UID).
	m_sPATIENT_NAME_FIRST = ri.m_sPATIENT_NAME_FIRST; //The first name of the patient .
	m_sPATIENT_NAME_MIDDLE = ri.m_sPATIENT_NAME_MIDDLE;//The middle name of the patient.
	m_sPATIENT_NAME_LAST = ri.m_sPATIENT_NAME_LAST; //The last name of the patient.
	m_sPATIENT_ID = ri.m_sPATIENT_ID;// The patient’s identification reference.
	m_sPATIENT_BIRTHDATE = ri.m_sPATIENT_BIRTHDATE;//The patient’s birthdate (yyyymmdd).
	m_nPATIENT_SEX = ri.m_nPATIENT_SEX; //The patient’s gender:0=Male1=Female2=Other
	m_sPATIENT_PACS_NAME = ri.m_sPATIENT_PACS_NAME; //The patient’s name in the hospital’s PACS system.
	m_sPATIENT_PACS_UID = ri.m_sPATIENT_PACS_UID; //The patient’s identifier in the hospital’s PACS system
	m_sPATIENT_INSTITUTE = ri.m_sPATIENT_INSTITUTE; //The institute associated with the patient.
	m_sPROCEDURE_INFO = ri.m_sPROCEDURE_INFO; //Procedure information group header.
	m_nPROCEDURE_VERSION = ri.m_nPROCEDURE_VERSION; //Procedure version (currently 1).
	m_sPROCEDURE_UID = ri.m_sPROCEDURE_UID; //Unique performed procedure identification number.
	m_sPROCEDURE_ACCESSIONNUMBER = ri.m_sPROCEDURE_ACCESSIONNUMBER; //The assigned procedure accession number .
	m_sPROCEDURE_TITLE = ri.m_sPROCEDURE_TITLE;//The procedure title (currently a copy of the procedure accession number).
	m_sPROCEDURE_SITE = ri.m_sPROCEDURE_SITE; //Site identifier where the procedure was performed.
	m_nPROCEDURE_STATUS = ri.m_nPROCEDURE_STATUS; //Procedure status:• 1=Open• 2=Closed
	m_nPROCEDURE_TYPE = ri.m_nPROCEDURE_TYPE; //Procedure type:• 1=Clinical• 2=Research• 3=Unknown
	m_sPROCEDURE_STARTEDDATETIME = ri.m_sPROCEDURE_STARTEDDATETIME; //Date and time the performed procedure was started.
	m_sPROCEDURE_CLOSEDDATETIME = ri.m_sPROCEDURE_CLOSEDDATETIME; //Date and time the performed procedure was closed.
	m_sPROCEDURE_COMMENTS = ri.m_sPROCEDURE_COMMENTS; //User-entered procedure comments.
	m_sPROCEDURE_LOCATION = ri.m_sPROCEDURE_LOCATION; //Location of the procedures files in the file system.
	m_sPROCEDURE_ISINDB = ri.m_sPROCEDURE_ISINDB; //Indicates whether the dataset is in the database:• 0=No• 1=Yes
	m_sDATASET_INFO = ri.m_sDATASET_INFO; //Dataset information group header.
	m_nDATASET_VERSION = ri.m_nDATASET_VERSION; //Dataset version number.

	m_sDATASET_UID = ri.m_sDATASET_UID; //Automatically generated DICOM unique dataset identifier.
	m_sDATASET_PATIENTUID = ri.m_sDATASET_PATIENTUID; //Automatically generated DICOM unique patient identifier (should be the same as m_sPATIENT_UID).
	m_sDATASET_PROCEDUREUID = ri.m_sDATASET_PROCEDUREUID; //Unique performed procedure identifier (should be the same as _PROCEDURE_UID).
	m_sDATASET_STATUS = ri.m_sDATASET_STATUS; //Dataset status:• Not reviewed• Accepted• Rejected• Unknown
	m_sDATASET_RPFILE = ri.m_sDATASET_RPFILE; //The name of the recording protocol used to record the data.
	m_sDATASET_PROCSTEPTITLE = ri.m_sDATASET_PROCSTEPTITLE; //The procedure title.
	m_sDATASET_PROCSTEPPROTOCOL = ri.m_sDATASET_PROCSTEPPROTOCOL; //The name of the defined procedure (study).
	m_sDATASET_PROCSTEPDESCRIPTION = ri.m_sDATASET_PROCSTEPDESCRIPTION; //Defined procedure description.
	m_sDATASET_COLLECTIONDATETIME = ri.m_sDATASET_COLLECTIONDATETIME; //Collection date and time of original data. (This value is carried through to all processed data.)
	m_sDATASET_COLLECTIONSOFTWARE = ri.m_sDATASET_COLLECTIONSOFTWARE; //The name and version of the recording program. (This value is carried through to all processed data.)
	m_sDATASET_CREATORDATETIME = ri.m_sDATASET_CREATORDATETIME; //Creation date and time.
	m_sDATASET_CREATORSOFTWARE = ri.m_sDATASET_CREATORSOFTWARE; //Creation application and version.
	m_sDATASET_KEYWORDS = ri.m_sDATASET_KEYWORDS; //Keywords entered by user.
	m_sDATASET_COMMENTS = ri.m_sDATASET_COMMENTS; //Comments entered by user.
	m_sDATASET_OPERATORNAME = ri.m_sDATASET_OPERATORNAME; //Operator name entered during the recording.
	m_sDATASET_LASTMODIFIEDDATETIME = ri.m_sDATASET_LASTMODIFIEDDATETIME; //Last modified date and time.
	m_bDATASET_NOMINALHCPOSITIONS = ri.m_bDATASET_NOMINALHCPOSITIONS; //Head position:• 0=Real (measured)• 1=Nominal
	m_sDATASET_COEFSFILENAME = ri.m_sDATASET_COEFSFILENAME; //Name of balancing coefficients file.
	m_sDATASET_SENSORSFILENAME = ri.m_sDATASET_SENSORSFILENAME; //Name of sensor description file.
	m_sDATASET_SYSTEM = ri.m_sDATASET_SYSTEM; //System type name.
	m_sDATASET_SYSTEMTYPE = ri.m_sDATASET_SYSTEMTYPE; //System type:• cMEG• fMEG
	m_dDATASET_LOWERBANDWIDTH = ri.m_dDATASET_LOWERBANDWIDTH; //Lower limit of bandwidth of data (Hz).
	m_dDATASET_UPPERBANDWIDTH = ri.m_dDATASET_UPPERBANDWIDTH; //Upper limit of bandwidth of data (Hz).
	m_bDATASET_ISINDB = ri.m_bDATASET_ISINDB; //Indicates whether the dataset is in the database:• 0=No• 1=Yes
	m_nDATASET_HZ_MODE = ri.m_nDATASET_HZ_MODE; //Head localization mode:
	m_sDATASET_MOTIONTOLERANCE = ri.m_sDATASET_MOTIONTOLERANCE; //Excessive head motion threshold.
	m_dDATASET_MAXHEADMOTION = ri.m_dDATASET_MAXHEADMOTION; //Maximum head motion during measurement.
	m_nDATASET_MAXHEADMOTIONTRIAL = ri.m_nDATASET_MAXHEADMOTIONTRIAL; //Trial containing the maximum head motion.
	m_sDATASET_MAXHEADMOTIONCOIL = ri.m_sDATASET_MAXHEADMOTIONCOIL; //Head localization coil with maximum head motion.


	return *this;
}
