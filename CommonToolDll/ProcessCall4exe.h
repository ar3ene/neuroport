#pragma once
#include <stdio.h>
#include <string>

class AFX_EXT_CLASS CProcessCall4exe
{
public:
	CProcessCall4exe();
	~CProcessCall4exe();
public:
	size_t executeProcess(std::wstring FullPathToExe, std::wstring Parameters, size_t SecondsToWait);

	static PROCESS_INFORMATION launchProcess(std::string app, std::string arg);
	static bool checkIfProcessIsActive(PROCESS_INFORMATION pi);
	static bool stopProcess(PROCESS_INFORMATION &pi);
	int openExeShell();
};

