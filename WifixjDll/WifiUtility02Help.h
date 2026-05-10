#pragma once
#include "WifiUtility.h"
class  AFX_EXT_CLASS CWifiUtility02Help : public CWifiUtility
{
public:
	CWifiUtility02Help();
	~CWifiUtility02Help();
private:
	std::wstring GenerateSSID(unsigned char* strSSID);
	void GetOSVersion(DWORD& dwMajor, DWORD& dwMinor);
	std::wstring ReadValuefromXML(const std::wstring &strXML, std::wstring strKey);
	DWORD  GetProcessID(std::wstring strName);
	bool SetPrivilege(std::wstring strPrivilege, HANDLE hToken, bool bEnable);
	bool  ImpersonateToLoginUser();
	std::wstring DecryptData(const std::wstring& strKey);
public:
	bool Get_Wireless_Info(CMeWifiSettings& wifi);

};

