#include "stdafx.h"
#include "MeWifiSettings.h"


CMeWifiSettings::CMeWifiSettings()
	:m_bConnected(false)
	, m_ulStrength(0)
	, m_strInterfaceGUID(L"")
	,m_strAdapter(L"")
	, m_strProfile(L"")
	, m_strSSID(L"")
	, m_strSecurity(L"")
	, m_strType(L"")
{
}


CMeWifiSettings::~CMeWifiSettings()
{
}
