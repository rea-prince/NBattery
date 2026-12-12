#include <Windows.h>
#include <winbase.h>
#include <shellapi.h>
#include <windef.h>

#include <stdio.h>

#define YOUR_AWESOME_ICON 510
#define YOUR_AWESOME_TITLE 222
#define YOUR_AWESOME_DESCRIPTION 007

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
		// .szTip = "Tooltip wow",
		// .szInfoTitle = L"BATTERY ALERT!!",
		// .szInfo = L"wo de pengyou, unplug thy laptop!!!",
	};

	// loading strings from the resource file

	int title_len = LoadStringW(GetModuleHandleW(NULL), YOUR_AWESOME_TITLE, notif.szInfoTitle, _countof(notif.szInfoTitle));
	int desc_len  = LoadStringW(GetModuleHandleW(NULL), YOUR_AWESOME_DESCRIPTION, notif.szInfo, _countof(notif.szInfo));

	BOOL added = Shell_NotifyIconW(NIM_ADD, &notif);
	Sleep(5000);
	Shell_NotifyIconW(NIM_DELETE, &notif);
}

int main(void)
{
	NotifyBattery();
	while (1) {
		if (GetBatteryPercentage() == 100)
			NotifyBattery();
		// stop for 5 mins
		Sleep(300000);
	}
	return 0;
}
