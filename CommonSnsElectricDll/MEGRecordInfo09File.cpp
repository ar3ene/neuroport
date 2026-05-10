#include "stdafx.h"
#include "MEGRecordInfo09File.h"

CMEGRecordInfo09File::CMEGRecordInfo09File(void)
{
}

CMEGRecordInfo09File::~CMEGRecordInfo09File(void)
{
}

int CMEGRecordInfo09File::serialize(CArchive& ar)
{

	DWORD   version = 20181223;
	CString magcod = _T("MEGRECORDINFO");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
	 
		if (this->serialize20181223(ar)) {
			ar.Flush(); return true;
		} else {
			return false;
		}
 
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not recording information file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case  20181223:
				return this->serialize20181223(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong recording file format!!?"));
				return false;
		}
	}
	return true;
}

int CMEGRecordInfo09File::serialize0Bk(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << m_nBkSamples;
		ar << m_nBkPreTrigPts;
		ar << m_dBkSamplRate;
		ar << m_bAntiAliasLpFtMvAv;
		ar << m_nResampleFactor;

	} else {
		ar >> m_nBkSamples;
		ar >> m_nBkPreTrigPts;
		ar >> m_dBkSamplRate;
		ar >> m_bAntiAliasLpFtMvAv;
		ar >> m_nResampleFactor;

	}
	return true;
}

int CMEGRecordInfo09File::serialize1Basic(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_nTrials;
		ar << m_nTrials_done;
		ar << m_nTrials_display;
		ar << m_bSave_trials;
		ar << m_nAvgdTrials;			//moved from the general parts, trials for averaging;
		ar << m_nAvgdValue;	        //trigger value for averaging;

		ar << m_nChannels;

		ar << m_nSamples;
		ar << m_nPreTrigPts;
		ar << m_dSampleRate;
		ar << m_dEpoch_time;

	} else {
		ar >> m_nTrials;
		ar >> m_nTrials_done;
		ar >> m_nTrials_display;
		ar >> m_bSave_trials;
		ar >> m_nAvgdTrials;			//moved from the general parts, trials for averaging;
		ar >> m_nAvgdValue;	        //trigger value for averaging;

		ar >> m_nChannels;

		ar >> m_nSamples;
		ar >> m_nPreTrigPts;
		ar >> m_dSampleRate;
		ar >> m_dEpoch_time;

	}

	return true;
}

int CMEGRecordInfo09File::serialize2AcqInfo(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_bAccept_reject_Flag;
		ar << m_nRun_time_display;
		ar << m_bZero_Head_Flag;
		ar << m_bArtifact_mode;
		ar << m_sAppName;
		ar << m_sDataOrigin;
		ar << m_sDataDescription;
		ar << m_sRecordDate;
		ar << m_sRecordTime;
		ar << m_sRun_name;
		ar << m_sRun_title;
		ar << m_sInstruments;
		ar << m_sCollect_descriptor;
		ar << m_sSubjectID;
		ar << m_sOperator;
		ar << m_sSensorFileName;
		ar << m_nRunDescriptLength;
		ar << m_sRun_descriptor;
		ar << m_nAcqHwID;

	} else {
		ar >> m_bAccept_reject_Flag;
		ar >> m_nRun_time_display;
		ar >> m_bZero_Head_Flag;
		ar >> m_bArtifact_mode;
		ar >> m_sAppName;
		ar >> m_sDataOrigin;
		ar >> m_sDataDescription;
		ar >> m_sRecordDate;
		ar >> m_sRecordTime;
		ar >> m_sRun_name;
		ar >> m_sRun_title;
		ar >> m_sInstruments;
		ar >> m_sCollect_descriptor;
		ar >> m_sSubjectID;
		ar >> m_sOperator;
		ar >> m_sSensorFileName;
		ar >> m_nRunDescriptLength;
		ar >> m_sRun_descriptor;
		ar >> m_nAcqHwID;
	}
	return true;
}

int CMEGRecordInfo09File::serialize3Trigger(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		//trigger;
		ar << m_nTrigger_mode;
		ar << m_nTotalTrigBins;
		ar << m_dwPrimaryTrigger;
		ar << m_dwTrigPolarityMask;
		for (int i = 0; i < MAX_TRIG_BINS; i++) {
			ar << m_dwSecondaryTrigger[i];
		}
	} else {
		//trigger;
		ar >> m_nTrigger_mode;
		ar >> m_nTotalTrigBins;
		ar >> m_dwPrimaryTrigger;
		ar >> m_dwTrigPolarityMask;
		for (int i = 0; i < MAX_TRIG_BINS; i++) {
			ar >> m_dwSecondaryTrigger[i];
		}
	}
	return true;
}

int CMEGRecordInfo09File::serialize4OnlineFilterNew(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		//on-line filtering;
		ar << m_dFrequency;
		ar << m_fFilterNotchWidth;
		ar << m_fFilterNotchCenter;
		ar << m_fFilterHighPass;
		ar << m_fFilterLowPass;
		const __int64 nF = m_OnlineFilter.GetSize();//OnlineFilter
		ar << nF;
		for (__int64 i = 0; i < nF; i++) {
			OnlineFilter* pF = (OnlineFilter*)m_OnlineFilter.GetAt(i);
			if (pF) {
				bHasData = true;
				ar << bHasData;
				ar << pF->fClass;
				ar << pF->freq;
				ar << pF->fType;
				ar << pF->numParam;
				if (pF->params) {
					ASSERT(pF->numParam > 0);
					bHasData = true;
					ar << bHasData;
					for (int i = 0; i < pF->numParam; i++) {
						ar << pF->params[i];
					}
				} else {
					bHasData = false;
					ar << bHasData;
				}
			} else {
				bHasData = false;
				ar << bHasData;
			}
		}

	} else {
		this->clearFilterInfo();

		//on-line filtering;
		ar >> m_dFrequency;
		ar >> m_fFilterNotchWidth;
		ar >> m_fFilterNotchCenter;
		ar >> m_fFilterHighPass;
		ar >> m_fFilterLowPass;
		__int64 nF;//OnlineFilter
		ar >> nF;
		for (__int64 i = 0; i < nF; i++) {
			ar >> bHasData;
			if (bHasData) {
				OnlineFilter* pF = new OnlineFilter();
				if (!pF) {
					::AfxMessageBox(_T("Is memory enough?!"));
					return false;
				}
				ar >> pF->fClass;
				ar >> pF->freq;
				ar >> pF->fType;
				ar >> pF->numParam;
				ar >> bHasData;
				if (bHasData) {
					ASSERT(pF->numParam > 0);
					pF->params = new double[pF->numParam];
					if (!pF->params) {
						::AfxMessageBox(_T("Is memory enough?!"));
						return false;
					}
					for (int i = 0; i < pF->numParam; i++) {
						ar >> pF->params[i];
					}
				}
				this->m_OnlineFilter.Add(pF);
			}
		}
	}
	return true;
}

int CMEGRecordInfo09File::serialize6Database(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_sPATIENT_INFO;//Patient information group header.
		ar << m_sPATIENT_UID; //Automatically generated DICOM unique patient identifier (UID).
		ar << m_sPATIENT_NAME_FIRST; //The first n ame of the patient .
		ar << m_sPATIENT_NAME_MIDDLE;//The middle name of the patient.
		ar << m_sPATIENT_NAME_LAST; //The last name of the patient.
		ar << m_sPATIENT_ID;// The patient’s identification reference.
		ar << m_sPATIENT_BIRTHDATE;//The patient’s birthdate (yyyymmdd).
		ar << m_nPATIENT_SEX; //The patient’s gender:0=Male1=Female2=Other
		ar << m_sPATIENT_PACS_NAME; //The patient’s name in the hospital’s PACS system.
		ar << m_sPATIENT_PACS_UID; //The patient’s identifier in the hospital’s PACS system
		ar << m_sPATIENT_INSTITUTE; //The institute associated with the patient.

		ar << m_sPROCEDURE_INFO; //Procedure information group header.
		ar << m_nPROCEDURE_VERSION; //Procedure version (currently 1).
		ar << m_sPROCEDURE_UID; //Unique performed procedure identification number.
		ar << m_sPROCEDURE_ACCESSIONNUMBER; //The assigned procedure accession number .
		ar << m_sPROCEDURE_TITLE;//The procedure title (currently a copy of the procedure accession number).
		ar << m_sPROCEDURE_SITE; //Site identifier where the procedure was performed.
		ar << m_nPROCEDURE_STATUS; //Procedure status:• 1=Open• 2=Closed
		ar << m_nPROCEDURE_TYPE; //Procedure type:• 1=Clinical• 2=Research• 3=Unknown
		ar << m_sPROCEDURE_STARTEDDATETIME; //Date and time the performed procedure was started.
		ar << m_sPROCEDURE_CLOSEDDATETIME; //Date and time the performed procedure was closed.
		ar << m_sPROCEDURE_COMMENTS; //User-entered procedure comments.
		ar << m_sPROCEDURE_LOCATION; //Location of the procedures files in the file system.
		ar << m_sPROCEDURE_ISINDB; //Indicates whether the dataset is in the database:• 0=No• 1=Yes
		ar << m_sDATASET_INFO; //Dataset information group header.
		ar << m_nDATASET_VERSION; //Dataset version number.

		ar << m_sDATASET_UID; //Automatically generated DICOM unique dataset identifier.
		ar << m_sDATASET_PATIENTUID; //Automatically generated DICOM unique patient identifier (should be the same as ar << m_sPATIENT_UID).
		ar << m_sDATASET_PROCEDUREUID; //Unique performed procedure identifier (should be the same as _PROCEDURE_UID).
		ar << m_sDATASET_STATUS; //Dataset status:• Not reviewed• Accepted• Rejected• Unknown
		ar << m_sDATASET_RPFILE; //The name of the recording protocol used to record the data.
		ar << m_sDATASET_PROCSTEPTITLE; //The procedure title.
		ar << m_sDATASET_PROCSTEPPROTOCOL; //The name of the defined procedure (study).
		ar << m_sDATASET_PROCSTEPDESCRIPTION; //Defined procedure description.
		ar << m_sDATASET_COLLECTIONDATETIME; //Collection date and time of original data. (This value is carried through to all processed data.)
		ar << m_sDATASET_COLLECTIONSOFTWARE; //The name and version of the recording program. (This value is carried through to all processed data.)
		ar << m_sDATASET_CREATORDATETIME; //Creation date and time.
		ar << m_sDATASET_CREATORSOFTWARE; //Creation application and version.
		ar << m_sDATASET_KEYWORDS; //Keywords entered by user.
		ar << m_sDATASET_COMMENTS; //Comments entered by user.
		ar << m_sDATASET_OPERATORNAME; //Operator name entered during the recording.
		ar << m_sDATASET_LASTMODIFIEDDATETIME; //Last modified date and time.

		ar << m_bDATASET_NOMINALHCPOSITIONS; //Head position:• 0=Real (measured)• 1=Nominal
		ar << m_sDATASET_COEFSFILENAME; //Name of balancing coefficients file.
		ar << m_sDATASET_SENSORSFILENAME; //Name of sensor description file.
		ar << m_sDATASET_SYSTEM; //System type name.
		ar << m_sDATASET_SYSTEMTYPE; //System type:• cMEG• fMEG
		ar << m_dDATASET_LOWERBANDWIDTH; //Lower limit of bandwidth of data (Hz).
		ar << m_dDATASET_UPPERBANDWIDTH; //Upper limit of bandwidth of data (Hz).
		ar << m_bDATASET_ISINDB; //Indicates whether the dataset is in the database:• 0=No• 1=Yes

		ar << m_nDATASET_HZ_MODE; //Head localization mode:
		ar << m_sDATASET_MOTIONTOLERANCE; //Excessive head motion threshold.
		ar << m_dDATASET_MAXHEADMOTION; //Maximum head motion during measurement.
		ar << m_nDATASET_MAXHEADMOTIONTRIAL; //Trial containing the maximum head motion.
		ar << m_sDATASET_MAXHEADMOTIONCOIL; //Head localization coil with maximum head motion.
	} else {
		ar >> m_sPATIENT_INFO;//Patient information group header.
		ar >> m_sPATIENT_UID; //Automatically generated DICOM unique patient identifier (UID).
		ar >> m_sPATIENT_NAME_FIRST; //The first n ame of the patient .
		ar >> m_sPATIENT_NAME_MIDDLE;//The middle name of the patient.
		ar >> m_sPATIENT_NAME_LAST; //The last name of the patient.
		ar >> m_sPATIENT_ID;// The patient’s identification reference.
		ar >> m_sPATIENT_BIRTHDATE;//The patient’s birthdate (yyyymmdd).
		ar >> m_nPATIENT_SEX; //The patient’s gender:0=Male1=Female2=Other
		ar >> m_sPATIENT_PACS_NAME; //The patient’s name in the hospital’s PACS system.
		ar >> m_sPATIENT_PACS_UID; //The patient’s identifier in the hospital’s PACS system
		ar >> m_sPATIENT_INSTITUTE; //The institute associated with the patient.

		ar >> m_sPROCEDURE_INFO; //Procedure information group header.
		ar >> m_nPROCEDURE_VERSION; //Procedure version (currently 1).
		ar >> m_sPROCEDURE_UID; //Unique performed procedure identification number.
		ar >> m_sPROCEDURE_ACCESSIONNUMBER; //The assigned procedure accession number .
		ar >> m_sPROCEDURE_TITLE;//The procedure title (currently a copy of the procedure accession number).
		ar >> m_sPROCEDURE_SITE; //Site identifier where the procedure was performed.
		ar >> m_nPROCEDURE_STATUS; //Procedure status:• 1=Open• 2=Closed
		ar >> m_nPROCEDURE_TYPE; //Procedure type:• 1=Clinical• 2=Research• 3=Unknown
		ar >> m_sPROCEDURE_STARTEDDATETIME; //Date and time the performed procedure was started.
		ar >> m_sPROCEDURE_CLOSEDDATETIME; //Date and time the performed procedure was closed.
		ar >> m_sPROCEDURE_COMMENTS; //User-entered procedure comments.
		ar >> m_sPROCEDURE_LOCATION; //Location of the procedures files in the file system.
		ar >> m_sPROCEDURE_ISINDB; //Indicates whether the dataset is in the database:• 0=No• 1=Yes
		ar >> m_sDATASET_INFO; //Dataset information group header.
		ar >> m_nDATASET_VERSION; //Dataset version number.

		ar >> m_sDATASET_UID; //Automatically generated DICOM unique dataset identifier.
		ar >> m_sDATASET_PATIENTUID; //Automatically generated DICOM unique patient identifier (should be the same as ar >> m_sPATIENT_UID).
		ar >> m_sDATASET_PROCEDUREUID; //Unique performed procedure identifier (should be the same as _PROCEDURE_UID).
		ar >> m_sDATASET_STATUS; //Dataset status:• Not reviewed• Accepted• Rejected• Unknown
		ar >> m_sDATASET_RPFILE; //The name of the recording protocol used to record the data.
		ar >> m_sDATASET_PROCSTEPTITLE; //The procedure title.
		ar >> m_sDATASET_PROCSTEPPROTOCOL; //The name of the defined procedure (study).
		ar >> m_sDATASET_PROCSTEPDESCRIPTION; //Defined procedure description.
		ar >> m_sDATASET_COLLECTIONDATETIME; //Collection date and time of original data. (This value is carried through to all processed data.)
		ar >> m_sDATASET_COLLECTIONSOFTWARE; //The name and version of the recording program. (This value is carried through to all processed data.)
		ar >> m_sDATASET_CREATORDATETIME; //Creation date and time.
		ar >> m_sDATASET_CREATORSOFTWARE; //Creation application and version.
		ar >> m_sDATASET_KEYWORDS; //Keywords entered by user.
		ar >> m_sDATASET_COMMENTS; //Comments entered by user.
		ar >> m_sDATASET_OPERATORNAME; //Operator name entered during the recording.
		ar >> m_sDATASET_LASTMODIFIEDDATETIME; //Last modified date and time.

		ar >> m_bDATASET_NOMINALHCPOSITIONS; //Head position:• 0=Real (measured)• 1=Nominal
		ar >> m_sDATASET_COEFSFILENAME; //Name of balancing coefficients file.
		ar >> m_sDATASET_SENSORSFILENAME; //Name of sensor description file.
		ar >> m_sDATASET_SYSTEM; //System type name.
		ar >> m_sDATASET_SYSTEMTYPE; //System type:• cMEG• fMEG
		ar >> m_dDATASET_LOWERBANDWIDTH; //Lower limit of bandwidth of data (Hz).
		ar >> m_dDATASET_UPPERBANDWIDTH; //Upper limit of bandwidth of data (Hz).
		ar >> m_bDATASET_ISINDB; //Indicates whether the dataset is in the database:• 0=No• 1=Yes

		ar >> m_nDATASET_HZ_MODE; //Head localization mode:
		ar >> m_sDATASET_MOTIONTOLERANCE; //Excessive head motion threshold.
		ar >> m_dDATASET_MAXHEADMOTION; //Maximum head motion during measurement.
		ar >> m_nDATASET_MAXHEADMOTIONTRIAL; //Trial containing the maximum head motion.
		ar >> m_sDATASET_MAXHEADMOTIONCOIL; //Head localization coil with maximum head motion.
	}
	return true;
}


int CMEGRecordInfo09File::serialize20181223(CArchive& ar)
{
	if (!this->serialize0Bk(ar)) return false;
	if (!this->serialize1Basic(ar)) return false;
	if (!this->serialize2AcqInfo(ar)) return false;
	if (!this->serialize3Trigger(ar)) return false;
	if (!this->serialize4OnlineFilterNew(ar)) return false;
	if (!this->serialize6Database(ar)) return false;

	if (ar.IsStoring()) {
		ar << m_nPATIENTID;
		ar << m_nHand;
		ar << m_dWeight;
		ar << m_dHight;
		ar << m_dTmin;
		ar << m_dTmax;
	} else {
		ar >> m_nPATIENTID;
		ar >> m_nHand;
		ar >> m_dWeight;
		ar >> m_dHight;
		ar >> m_dTmin;
		ar >> m_dTmax;
	}

	return true;

}
