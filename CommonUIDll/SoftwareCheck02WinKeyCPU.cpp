#include "stdafx.h"
#include "SoftwareCheck02WinKeyCPU.h"

#define EXTRACT_KEY_OFFSET		52
#define EXTRACT_KEY_LEN			15
#define DIGITAL_PRODUCT_ID_LEN	164
#define KEY_SEP_LEN				5
#define BITS_PER_BYTE			8
#define CD_KEY_LEN				30
#define KEYCHARS_LEN            24
#define KEYCHARS_ME              7

#define UNICODE_UNKNOW 0
#define UNICODE_FALSE  1
#define UNICODE_TRUE   2


static CHAR sCDKey[CD_KEY_LEN] = { 0 };
static TCHAR tsstring[CD_KEY_LEN] = { 0 };
static BOOL bUnicode = UNICODE_UNKNOW;

static CHAR sCDKeyR[CD_KEY_LEN] = { 0 };		 //revised
static TCHAR tsstringR[CD_KEY_LEN] = { 0 };		 //revised;

static CHAR sCDKeyM[KEYCHARS_ME] = { '1', '4', '1', '0', '3', '0' };		 //revised
static TCHAR tsstringM[KEYCHARS_ME] = { '1', '4', '1', '0', '3', '0' };		 //{ _T("1"), _T("4"), _T("1"), _T("0"), _T("3"), _T("0") };		 //revised;

static TCHAR tsstringMR[KEYCHARS_ME] = { '1', '4', '1', '0', '3', '0' };		 //{ _T("1"), _T("4"), _T("1"), _T("0"), _T("3"), _T("0") };		 //revised;

static int CPUInfo[4] = { -1 };													     //local information obtained from Users;
static CString CBRXPRD4ID[4] = { _T("BRNX"), _T("14PRD"), _T("88CID"),_T("9CC9") };//Lock = CPU + prdID the Uid has to be paried with the Key;
static CString CACTXYX4ID[4] = { _T("99THK"), _T("ACTK"), _T("XYX"), _T("88THK") }; //Key = actID + CPU;



static CString magicWordBrainX = _T("BRX"); //BRAINX
static CString magicWordMEGPrcs = _T("MEP"); //MEG Process



CSoftwareCheck02WinKeyCPU::CSoftwareCheck02WinKeyCPU()
{
}

CSoftwareCheck02WinKeyCPU::~CSoftwareCheck02WinKeyCPU()
{
}

CString CSoftwareCheck02WinKeyCPU::getWindowKey()
{

	BYTE digitalProductID[DIGITAL_PRODUCT_ID_LEN];
	DWORD dataLength = DIGITAL_PRODUCT_ID_LEN;
	HKEY hRegistryKey;

	DWORD regOption = KEY_READ | ((sizeof(void*) == 4) ? KEY_WOW64_64KEY : 0);
	HRESULT regResult = RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\MICROSOFT\\Windows NT\\CurrentVersion"),
		REG_OPTION_NON_VOLATILE, regOption, &hRegistryKey);
	if (regResult == S_OK) {
		regResult = RegQueryValueEx(hRegistryKey, _T("DigitalProductId"), NULL, NULL, digitalProductID, &dataLength);
		RegCloseKey(hRegistryKey);
	}
	if (regResult != S_OK){
		return "NOKEY";
	}

	const CHAR* keyChars = "BCDFGHJKMPQRTVWXY2346789";


	CHAR* curCDKeyChar = sCDKey + CD_KEY_LEN - 1;
	*curCDKeyChar-- = 0;
	for (int byteCounter = 1; byteCounter < (KEYCHARS_LEN + 2); byteCounter++) {
		int nCur = 0;
		BYTE * productKeyExtract = digitalProductID + EXTRACT_KEY_OFFSET + EXTRACT_KEY_LEN - 1;
		for (int extractIndex = 0; extractIndex < EXTRACT_KEY_LEN; extractIndex++) {
			nCur = (nCur << BITS_PER_BYTE) ^ *productKeyExtract;
			*productKeyExtract-- = nCur / KEYCHARS_LEN;
			nCur %= KEYCHARS_LEN;
		}
		*curCDKeyChar-- = keyChars[nCur];

		if (!(byteCounter % KEY_SEP_LEN))
			*curCDKeyChar-- = '-';
	}

	CString key;
	if (sizeof(TCHAR) != sizeof(CHAR)) {
		MultiByteToWideChar(CP_ACP, 0, sCDKey, CD_KEY_LEN, tsstring, CD_KEY_LEN);

		key = tsstring;
		TRACE(key + "\n");
		bUnicode = UNICODE_TRUE;
		return key;
		//return tsstring;
	} else{
		key = sCDKey;
		TRACE(key + "\n");
		bUnicode = UNICODE_FALSE;
		return key;
		//return (TCHAR*)sCDKey;
	}

	/*
	In all versions of Windows since Windows 98, including Windows 8, Windows 7, Windows Vista, and Windows XP, product keys are of the 5x5 set (25-character) form as in xxxxx-xxxxx-xxxxx-xxxxx-xxxxx.

	Older versions of Windows, like Windows NT and Windows 95, had 20-character product keys that took the form of xxxxx-xxx-xxxxxxx-xxxxx.
	*/

}

CString CSoftwareCheck02WinKeyCPU::encodeWinKey()
{
	CString sKey = this->getWindowKey();
	CString sKeyR;
	int block = 0;
	switch (bUnicode){
	case UNICODE_TRUE:
		for (int i = 0; i < CD_KEY_LEN; i += 6){//every five chars as a group

			int max = (i + 5) - 1;
			for (int ii = i, j = max; ii <= max; ii++, j--){
				tsstringR[j] = tsstring[ii];
			}
			tsstringR[max + 1] = tsstringM[block];
		}
		sKeyR =   tsstringR;
		sKeyR += "U";
		return sKeyR;
		break;
	case UNICODE_FALSE:
		for (int i = 0; i < CD_KEY_LEN; i += 6){//every five chars as a group

			int max = (i + 5) - 1;
			for (int ii = i, j = max; ii <= max; ii++, j--){
				sCDKeyR[j] = sCDKey[ii];
			}
			sCDKeyR[max + 1] = sCDKeyM[block];
		}
		sKeyR = sCDKeyR;
		sKeyR += "C";
		return sKeyR;
		break;
	default:
		::AfxMessageBox(_T("Finding Software Key Error!"));
	}

	return sKeyR;
}


int CSoftwareCheck02WinKeyCPU::decodeWinKey(CString sActCode)
{
	CString sKey = this->getWindowKey();
	int sz = sActCode.GetLength(); 
	if (sz < CD_KEY_LEN) return false;
	BOOL bUnic = UNICODE_TRUE;
	if ((sz - 1) == sActCode.ReverseFind(_T('U'))){
	} 

	CString sKeyR;
	int block = 0;
	switch (bUnicode){
	case UNICODE_TRUE:
		for (int i = 0; i < CD_KEY_LEN; i += 6){//every five chars as a group

			int max = (i + 5) - 1;
			for (int ii = i, j = max; ii <= max; ii++, j--){
				tsstringR[j] = tsstring[ii];
			}
			tsstringR[max + 1] = tsstringM[block];
		}
		sKeyR =   tsstringR;
		sKeyR += "U";
 		break;
	case UNICODE_FALSE:
		for (int i = 0; i < CD_KEY_LEN; i += 6){//every five chars as a group

			int max = (i + 5) - 1;
			for (int ii = i, j = max; ii <= max; ii++, j--){
				sCDKeyR[j] = sCDKey[ii];
			}
			sCDKeyR[max + 1] = sCDKeyM[block];
		}
		sKeyR = sCDKeyR;
		sKeyR += "C";
		return true;
		break;
	default:
		::AfxMessageBox(_T("Finding Software Key Error!"));
	}

	return false;
}

CString CSoftwareCheck02WinKeyCPU::getCpuPrdCode2LockString()
{
	__cpuid(CPUInfo, 0);
	if (CPUInfo[0] < 4){
		AfxMessageBox(_T("Get CUP information error!?"));
		return ""; //Error on retrieving
 	}

	CString s, uid;// key;
	for (int i = 0, j = 3; i <= 3; i++, j--){
		s.Format(_T("%x-%s-"), CPUInfo[i], CBRXPRD4ID[i]);
		uid += s;
	}
	uid.MakeUpper();
	TRACE(uid + "\n");
	return uid;


	//s.Format(_T("%.2x-%.2x-"), tsstringM[i], CPUInfo[i]);
	//sKey += s;
	//sKey.MakeUpper();
	//sKey.MakeReverse();
	//stringstream st;
	//for (int i = 0; i <= 3; i++){
	//	st << CPUInfo[i];
	//}
	//return st.str();
	//return CString();
}


CString CSoftwareCheck02WinKeyCPU::getActCpuKey4CpuPrdCode(CString sCpuPrdCode)
{
	CString cpu[4], prdId[4];
	int curPos = 0;
	for (int i = 0, j = 3; i <= 3; i++, j--){
		//swscanf(sUid, _T("%s-%s-"), cpu[i], mr[i]);
		cpu[i] = sCpuPrdCode.Tokenize(_T("-"), curPos);
		prdId[i] = sCpuPrdCode.Tokenize(_T("-"), curPos);

		TRACE(cpu[i]);
	}



	CString s, sActCupkey;
	for (int i = 0; i <= 3; i++){
		s.Format(_T("%s-%s-"), CACTXYX4ID[i], cpu[i]);
		sActCupkey += s;
	}

	sActCupkey.MakeUpper(); //reverse
	TRACE(sActCupkey + "\n");

	return sActCupkey;

	//for (int i = 0, j = 3; i <= 3; i++, j--){
	//	if (CPUInfoR[i] != CPUInfo[i]){
	//		AfxMessageBox(_T("The softw key is NOT correct!? Please contact the vendoer!"));
	//		return " ";
	//	}
	//}

	//stringstream st;
	//for (int i = 0; i <= 3; i++){
	//	st << CPUInfo[i];
	//}

	//return st.str();

	//return CString();
}

int CSoftwareCheck02WinKeyCPU::checkActCpuKeyString2CPU_ID(CString sActCpu, BOOL bSilent)
{

	int nSz = sActCpu.GetLength();
	if (nSz < 4){
		if (bSilent){
			return false;
		}
		AfxMessageBox(_T("The active key is NOT correct!? Please contact the vender!"));
		return false;
	}
 
	CString cpu[4], actID[4];
	int curPos = 0;
	for (int i = 0, j = 3; i <= 3; i++, j--){
		//swscanf(sUid, _T("%s-%s-"), cpu[i], mr[i]);
		actID[i] = sActCpu.Tokenize(_T("-"), curPos);
		cpu[i] = sActCpu.Tokenize(_T("-"), curPos);

		TRACE(cpu[i]);
	}
 
	__cpuid(CPUInfo, 0);
	if (CPUInfo[0] < 4){
		if (bSilent){
			return false;
		}
		AfxMessageBox(_T("Get Ckpeuy error!?"));
		return false; //Error on retrieving
	}

	CString sCpu;
	for (int i = 0, j = 3; i <= 3; i++, j--){

		//check local CPU;
		sCpu.Format(_T("%x"), CPUInfo[i]);
		sCpu.MakeUpper();
		if (0 != cpu[i].Compare(sCpu)){
			if (bSilent){
				return false;
			}
			AfxMessageBox(_T("The softw key is NOT correct!? Please contact the vendoer!"));
			return false;
		}

		//check my hard coded magic words in the program;
		if (0 != actID[i].Compare(CACTXYX4ID[i])) {
			if (bSilent){
				return false;
			}
			AfxMessageBox(_T("The softw key is NOT correct!? Please contact the vender!"));
			return false;
		}
	}

	return true;

/*	for (int i = 0, j = 3; i <= 3; i++, j--){
		if (cpu[i] != CPUInfo[i]){
			AfxMessageBox(_T("The softw key is NOT correct!? Please contact the vendoer!"));
			return false;
		}
	}*/	//TCHAR tsstringTemp[KEYCHARS_ME] = { '1', '4', '1', '0', '3', '0' };		 //{ _T("1"), _T("4"), _T("1"), _T("0"), _T("3"), _T("0") };		 //revised;
	//int CPUInfoTemp[4] = { -1 };

	//for (int i = 0, j = 3; i <= 3; i++, j--){
	//	swscanf(sActCode, _T("%.2x-%.2x-"), CPUInfoTemp[i], tsstringTemp[i]);
	//}	//stringstream st;
	//for (int i = 0; i <= 3; i++){
	//	st << CPUInfo[i];
	//}

	//return st.str();

	//return CString();
}
