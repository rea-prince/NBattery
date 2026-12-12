#ifndef UTILS_C
#define UTILS_C

#include "common.h"

// sorry not sorry
extern NOTIFYICONDATAW notif;

BYTE GetBatteryPercentage()
{
	SYSTEM_POWER_STATUS status = {0};
	GetSystemPowerStatus(&status);
	return status.BatteryLifePercent;
}

// add notif icon to the window
void AddIcon(HWND hwnd)
{
	// initialize notif struct
	notif = (NOTIFYICONDATAW) {
		.cbSize = sizeof(notif),
		.hWnd = hwnd,
		.uID = 1,
		.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP,
		.uCallbackMessage = WM_TRAYICON, // send messages to tray icon

		// change default icon https://learn.microsoft.com/en-us/windows/win32/menurc/about-icons
		.hIcon = LoadIcon(NULL, IDI_APPLICATION),
		// or use custom icon
		// .hIcon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(YOUR_AWESOME_ICON)),

		.szTip = L"NBattery",
		.dwInfoFlags = NIIF_INFO
	};

	LoadStringW(GetModuleHandleW(NULL), YOUR_AWESOME_TITLE, notif.szInfoTitle, _countof(notif.szInfoTitle));
	LoadStringW(GetModuleHandleW(NULL), YOUR_AWESOME_DESCRIPTION, notif.szInfo, _countof(notif.szInfo));

	Shell_NotifyIcon(NIM_ADD, &notif);
}

// send notif
void NotifyBattery()
{
	notif.uFlags |= NIF_INFO;
	Shell_NotifyIconW(NIM_MODIFY, &notif);
	notif.uFlags &= ~NIF_INFO; // so later modifies don't re-show the balloon
}

#endif
