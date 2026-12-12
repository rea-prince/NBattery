#include "common.h"

NOTIFYICONDATAW notif;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
) {

	// register window class

	const wchar_t CLASS_NAME[]  = L"NBattery Window Class";

	WNDCLASS wc = {
		.lpfnWndProc = WindowProc,
		.hInstance = hInstance,
		.lpszClassName = CLASS_NAME
	};

	if (!RegisterClass(&wc))
		return 0;

	// create window

	HWND hwnd = CreateWindowEx(
		0, CLASS_NAME, L"NBattery", WS_POPUP,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
		NULL, NULL, hInstance, NULL
	);

	if (hwnd == NULL)
		return 0;

	// add the icon

	AddIcon(hwnd);

	// this will send WM_TIMER
	SetTimer(hwnd, 1, 300000, NULL); // every 5 minutes

	// run message loop

	MSG msg = { };

	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}

LRESULT CALLBACK WindowProc(
	HWND hwnd,
	UINT uMsg,
	WPARAM wParam,
	LPARAM lParam
) {
	switch (uMsg) {

		// quit
		case WM_DESTROY: {
			Shell_NotifyIcon(NIM_DELETE, &notif);
			PostQuitMessage(0);
		} return 0;

		// exit menu
		case WM_TRAYICON: {
			if (LOWORD(lParam) == WM_RBUTTONUP) {
				POINT pt;
				GetCursorPos(&pt);

				HMENU menu = CreatePopupMenu();
				AppendMenu(menu, MF_STRING, ID_TRAY_EXIT, L"Exit");

				SetForegroundWindow(hwnd);  // needed so the menu closes when you click away
				TrackPopupMenu(menu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, NULL);
				PostMessage(hwnd, WM_NULL, 0, 0);

				DestroyMenu(menu);
			}
		} return 0;

		// timer end
		case WM_TIMER: {
			if (GetBatteryPercentage() == 100)
				NotifyBattery();
		} return 0;

		// kill command
		case WM_COMMAND: {
			if (LOWORD(wParam) == ID_TRAY_EXIT)
				DestroyWindow(hwnd);
		} return 0;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
