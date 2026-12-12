#ifndef UTILS_C
#define UTILS_C

#include "common.h"

BYTE GetBatteryPercentage()
{
	SYSTEM_POWER_STATUS status = {0};
	GetSystemPowerStatus(&status);
	return status.BatteryLifePercent;
}

void NotifyBattery()
{
	NOTIFYICONDATAW notif = {
		.cbSize = sizeof(NOTIFYICONDATAW),
		.uID = 1,
		.hWnd = GetConsoleWindow(),

		// change default icon https://learn.microsoft.com/en-us/windows/win32/menurc/about-icons
		.hIcon = LoadIconW(NULL, (LPCWSTR) IDI_INFORMATION),
		// or use custom icon
		// .hIcon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(YOUR_AWESOME_ICON)),

		.uFlags = NIF_INFO  | NIF_ICON,
	};

	// loading strings from the resource file

	LoadStringW(GetModuleHandleW(NULL), YOUR_AWESOME_TITLE, notif.szInfoTitle, _countof(notif.szInfoTitle));
	LoadStringW(GetModuleHandleW(NULL), YOUR_AWESOME_DESCRIPTION, notif.szInfo, _countof(notif.szInfo));

	Shell_NotifyIconW(NIM_ADD, &notif);
	Sleep(5000);
	Shell_NotifyIconW(NIM_DELETE, &notif);
}

#endif
