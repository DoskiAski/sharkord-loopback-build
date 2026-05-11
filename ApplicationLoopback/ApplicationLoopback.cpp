// ApplicationLoopback.cpp : This file contains the 'main' function. Program execution begins and ends there.
// Modified by Sharkord: supports optional second argument "include" (default) or "exclude" to
// capture everything EXCEPT the given process tree (uses PROCESS_LOOPBACK_MODE_EXCLUDE_TARGET_PROCESS_TREE).

#include <Windows.h>
#include <iostream>
#include <io.h>
#include <psapi.h>
#include <tchar.h>
#include <fcntl.h>
#include <cwchar>
#include "LoopbackCapture.h"

int wmain(int argc, wchar_t* argv[])
{
	if (argc < 2 || argc > 3)
	{
		return 0;
	}

	DWORD processId = wcstoul(argv[1], nullptr, 0);
	if (processId == 0)
	{
		return 0;
	}

	bool includeProcessTree = true;
	if (argc == 3)
	{
		if (_wcsicmp(argv[2], L"exclude") == 0 || _wcsicmp(argv[2], L"excludetree") == 0)
		{
			includeProcessTree = false;
		}
	}

	if (_setmode(_fileno(stdout), _O_BINARY) == -1)
	{
		std::wcerr << L"Failed to set mode to binary for stdout.\n";
		return 1;
	}

	CLoopbackCapture loopbackCapture;
	HRESULT hr = loopbackCapture.StartCaptureAsync(processId, includeProcessTree);
	if (FAILED(hr))
	{
		wil::unique_hlocal_string message;
		FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_ALLOCATE_BUFFER, nullptr, hr,
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (PWSTR)&message, 0, nullptr);
		std::wcerr << L"Failed to start capture\n0x" << std::hex << hr << L": " << message.get() << L"\n";
		return 1;
	}

	int ch = std::getchar();
	if (ch == EOF) {
		std::wcerr << L"Error reading input from getchar.\n";
	}

	return 0;
}
