#include "stdafx.h"
#include "CheckOs.h"
#include <string>
#include <windows.h>
#include <stdio.h>
#include <VersionHelpers.h>
#include <stdint.h>
#include <memory>
 
#include <tchar.h>
#include <stdio.h>
#include <psapi.h>

using namespace std;



#pragma comment(lib, "version.lib" )
CCheckOs::CCheckOs()
{
}


CCheckOs::~CCheckOs()
{
}


int CCheckOs::check()
{
	return false;

	//DWORD dwVersion = 0;
	//DWORD dwMajorVersion = 0;
	//DWORD dwMinorVersion = 0;
	//DWORD dwBuild = 0;

	//dwVersion = GetVersion();

	//// Get the Windows version.

	//dwMajorVersion = (DWORD)(LOBYTE(LOWORD(dwVersion)));
	//dwMinorVersion = (DWORD)(HIBYTE(LOWORD(dwVersion)));

	//// Get the build number.

	//if (dwVersion < 0x80000000)
	//	dwBuild = (DWORD)(HIWORD(dwVersion));

	//printf("Version is %d.%d (%d)\n",
	//	   dwMajorVersion,
	//	   dwMinorVersion,
	//	   dwBuild);

	//OSVERSIONINFOEX InfoStruct;
	//int bOSVERSIONINFOEX;
	//string temp = "";
	//int osid = 0;

	////write_logfile("checking OS version");
	//ZeroMemory(&InfoStruct, sizeof(OSVERSIONINFOEX));
	//InfoStruct.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

	//if (!(bOSVERSIONINFOEX = GetVersionEx((OSVERSIONINFO*)&InfoStruct))) {
	//	InfoStruct.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	//	if (!GetVersionEx((OSVERSIONINFO*)&InfoStruct))
	//		return -1;
	//}

	//if (InfoStruct.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) {
	//	if (InfoStruct.dwMajorVersion == 4 && InfoStruct.dwMinorVersion == 0) {
	//		temp += "Windows 95 ";
	//		if (InfoStruct.szCSDVersion[1] == 'C' || InfoStruct.szCSDVersion[1] == 'A')
	//			temp += "OSR2";
	//	} else if (InfoStruct.dwMajorVersion == 4 && InfoStruct.dwMinorVersion == 10) {
	//		temp += "Windows 98 ";
	//		if (InfoStruct.szCSDVersion[1] == 'A')
	//			temp += "SE";
	//	} else if (InfoStruct.dwMajorVersion == 4 && InfoStruct.dwMinorVersion == 90) {
	//		temp += "Windows Me";
	//	}
	//} else if (InfoStruct.dwPlatformId == VER_PLATFORM_WIN32s) {
	//	temp += "Microsoft Win32s";
	//} else if (InfoStruct.dwPlatformId == VER_PLATFORM_WIN32_NT) {
	//	if (InfoStruct.dwMajorVersion == 5 && InfoStruct.dwMinorVersion == 2)
	//		temp += "Windows Server 2003 family";
	//	else if (InfoStruct.dwMajorVersion == 5 && InfoStruct.dwMinorVersion == 1)
	//		temp += "Windows XP ";
	//	else if (InfoStruct.dwMajorVersion == 5 && InfoStruct.dwMinorVersion == 0)
	//		temp += "Windows 2000 ";
	//	else if (InfoStruct.dwMajorVersion <= 4)
	//		temp += "Windows NT ";
	//	else if (InfoStruct.dwMajorVersion == 6) {
	//		if (InfoStruct.dwMinorVersion == 0) {
	//			if (InfoStruct.wProductType == VER_NT_WORKSTATION)
	//				temp += "Windows Vista ";
	//			else temp += "Windows Server 2008 ";
	//		}

	//		if (InfoStruct.dwMinorVersion == 1) {
	//			if (InfoStruct.wProductType == VER_NT_WORKSTATION) {
	//				temp += "Windows 7 "; osid = 1;
	//			} else temp += "Windows Server 2008 R2 ";
	//		}
	//	}
	//	if (bOSVERSIONINFOEX) {
	//		if (InfoStruct.wProductType == VER_NT_WORKSTATION) {
	//			if (InfoStruct.dwMajorVersion == 4)
	//				temp += "Workstation 4.0 ";
	//			else if (InfoStruct.wSuiteMask & VER_SUITE_PERSONAL)
	//				temp += "Home Edition ";
	//			else temp += "Professional ";
	//		}
	//	} else if (InfoStruct.wProductType == VER_NT_SERVER) {
	//		if (InfoStruct.dwMajorVersion == 5 && InfoStruct.dwMinorVersion == 2) {
	//			if (InfoStruct.wSuiteMask & VER_SUITE_DATACENTER)
	//				temp += "Datacenter Edition ";
	//			else if (InfoStruct.wSuiteMask & VER_SUITE_ENTERPRISE)
	//				temp += "Enterprise Edition ";
	//			else if (InfoStruct.wSuiteMask & VER_SUITE_BLADE)
	//				temp += "Web Edition";
	//			else
	//				temp += "stan**** Edition ";
	//		} else if (InfoStruct.dwMajorVersion == 5 && InfoStruct.dwMinorVersion == 0) {
	//			if (InfoStruct.wSuiteMask & VER_SUITE_DATACENTER)
	//				temp += "Datacenter Server ";
	//			else if (InfoStruct.wSuiteMask & VER_SUITE_ENTERPRISE)
	//				temp += "Advanced Server ";
	//			else
	//				temp += "Server ";
	//		} else {
	//			if (InfoStruct.wSuiteMask & VER_SUITE_ENTERPRISE)
	//				temp += "Server 4.0, Enterprise Edition ";
	//			else
	//				temp += "Server 4.0 ";
	//		}
	//	}
	//}
	//write_logfile("OS version: %s", (char *)temp.data());
	//return osid;
}


int CCheckOs::isXpNew()
{
	WCHAR* version[MAX_PATH];
	size_t maxlen = MAX_PATH;

	WCHAR path[_MAX_PATH];
	if (!GetSystemDirectoryW(path, _MAX_PATH))
		return false;

	wcscat_s(path, L"\\kernel32.dll");

	//
	// Based on example code from this article
	// http://support.microsoft.com/kb/167597
	//

	DWORD handle;
#if (_WIN32_WINNT >= _WIN32_WINNT_VISTA)
	DWORD len = GetFileVersionInfoSizeExW(FILE_VER_GET_NEUTRAL, path, &handle);
#else
	DWORD len = GetFileVersionInfoSizeW(path, &handle);
#endif
	if (!len)
		return false;

	std::unique_ptr<uint8_t> buff(new (std::nothrow) uint8_t[len]);
	if (!buff)
		return false;

#if (_WIN32_WINNT >= _WIN32_WINNT_VISTA)
	if (!GetFileVersionInfoExW(FILE_VER_GET_NEUTRAL, path, 0, len, buff.get()))
#else
	if (!GetFileVersionInfoW(path, 0, len, buff.get()))
#endif
	//	return false;

	VS_FIXEDFILEINFO *vInfo = nullptr;
	UINT infoSize;

	//if (!VerQueryValueW(buff.get(), L"\\", reinterpret_cast<LPVOID*>(&vInfo), &infoSize))
	//	return false;

	//if (!infoSize)
	//	return false;

	//swprintf_s(version, maxlen , L"%u.%u.%u.%u",
	//		   HIWORD(vInfo->dwFileVersionMS),
	//		   LOWORD(vInfo->dwFileVersionMS),
	//		   HIWORD(vInfo->dwFileVersionLS),
	//		   LOWORD(vInfo->dwFileVersionLS));

	return true;

	//OSVERSIONINFO osvi;
	//BOOL bIsWindowsXPorLater;

	//ZeroMemory(&osvi, sizeof(OSVERSIONINFO));
	//osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

	//GetVersionEx(&osvi);

	//bIsWindowsXPorLater =
	//	((osvi.dwMajorVersion > 5) ||
	//	((osvi.dwMajorVersion == 5) && (osvi.dwMinorVersion >= 1)));

	//if (bIsWindowsXPorLater)
	//	printf("The system meets the requirements.\n");
	//else printf("The system does not meet the requirements.\n");

	//OSVERSIONINFOEX info;
	//ZeroMemory(&info, sizeof(OSVERSIONINFOEX));
	//info.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
	//GetVersionEx(&info);

	//double version;

	//version = info.dwMajorVersion
	//	+ (info.dwMinorVersion / 10.0)
	//	- (info.wProductType == VER_NT_WORKSTATION) ? 0.5 : 0.0;

	//return version;

	//BOOL IsXPOrGreater;
	//OSVERSIONINFO osver;
	//osver.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	//GetVersionEx(&osver);
	//if ((osver.dwMajorVersion >= 5) && (osver.dwMinorVersion >= 1)) IsXPOrGreater = TRUE;
	//else if (osver.dwMajorVersion >= 6) IsXPOrGreater = TRUE;
	//else IsXPOrGreater = FALSE;

	return 0;
}


int CCheckOs::traceOs()
{
	if (IsWindowsXPOrGreater()) {
		printf("XPOrGreater\n");
	}

	if (IsWindowsXPSP1OrGreater()) {
		printf("XPSP1OrGreater\n");
	}

	if (IsWindowsXPSP2OrGreater()) {
		printf("XPSP2OrGreater\n");
	}

	if (IsWindowsXPSP3OrGreater()) {
		printf("XPSP3OrGreater\n");
	}

	if (IsWindowsVistaOrGreater()) {
		printf("VistaOrGreater\n");
	}

	if (IsWindowsVistaSP1OrGreater()) {
		printf("VistaSP1OrGreater\n");
	}

	if (IsWindowsVistaSP2OrGreater()) {
		printf("VistaSP2OrGreater\n");
	}

	if (IsWindows7OrGreater()) {
		printf("Windows7OrGreater\n");
	}

	if (IsWindows7SP1OrGreater()) {
		printf("Windows7SP1OrGreater\n");
	}

	if (IsWindows8OrGreater()) {
		printf("Windows8OrGreater\n");
	}

	if (IsWindows8Point1OrGreater()) {
		printf("Windows8Point1OrGreater\n");
	}

	//if (IsWindows10OrGreater()) {
	//	printf("Windows10OrGreater\n");
	//}

	if (IsWindowsServer()) {
		printf("Server\n");
	} else {
		printf("Client\n");
	}

	return 0;
}


int CCheckOs::process()
{
	DWORD aProcesses[1024];
	DWORD cbNeeded;
	DWORD cProcesses;
	unsigned int i;

	// Get the list of process identifiers.

	if (!EnumProcesses(aProcesses, sizeof(aProcesses), &cbNeeded))
		return 1;

	// Calculate how many process identifiers were returned.

	cProcesses = cbNeeded / sizeof(DWORD);

	// Print the names of the modules for each process.

	for (i = 0; i < cProcesses; i++) {
		PrintModules(aProcesses[i]);
	}

	return 0;
}


int CCheckOs::PrintModules(DWORD processID)
{
	HMODULE hMods[1024];
	HANDLE hProcess;
	DWORD cbNeeded;
	unsigned int i;

	// Print the process identifier.

	printf("\nProcess ID: %u\n", processID);

	// Get a handle to the process.

	hProcess = OpenProcess(PROCESS_QUERY_INFORMATION |
						   PROCESS_VM_READ,
						   FALSE, processID);
	if (NULL == hProcess)
		return 1;

	// Get a list of all the modules in this process.

	if (EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded)) {
		for (i = 0; i < (cbNeeded / sizeof(HMODULE)); i++) {
			TCHAR szModName[MAX_PATH];

			// Get the full path to the module's file.

			if (GetModuleFileNameEx(hProcess, hMods[i], szModName,
				sizeof(szModName) / sizeof(TCHAR))) {
				// Print the module name and handle value.

				_tprintf(TEXT("\t%s (0x%08X)\n"), szModName, hMods[i]);
			}
		}
	}

	// Release the handle to the process.

	CloseHandle(hProcess);

	return 0;
}
