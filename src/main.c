#include "common.h"
#include "utils.h"
#include <winbase.h>

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
) {

	// register window class

	const wchar_t CLASS_NAME[]  = L"NBattery Window Class";
	const wchar_t WindowTitle[]  = L"NBattery";

	WNDCLASS wc = {
		.lpfnWndProc = WindowProc,
		.hInstance = hInstance,
		.lpszClassName = CLASS_NAME
	};

	if (!RegisterClass(&wc))
		return 0;

	// create window

	HWND hwnd = CreateWindowEx(
		0,
		CLASS_NAME,
		WindowTitle,
		WS_OVERLAPPEDWINDOW,

		// size and position

		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,

		NULL,
		NULL,
		hInstance,
		NULL
	);

	if (hwnd == NULL)
		return 0;

	ShowWindow(hwnd, nCmdShow);

	// run message loop

	MSG msg = { };

	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	// while (1) {
	// 	if (GetBatteryPercentage() == 100)
	// 		NotifyBattery();
	// 	// stop for 5 mins
	// 	Sleep(300000);
	// }
	return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg) {
		case WM_DESTROY: {
			PostQuitMessage(0);

		} return 0;

		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);

			// All painting occurs here, between BeginPaint and EndPaint.

			FillRect(hdc, &ps.rcPaint, (HBRUSH) (COLOR_WINDOW+1));

			EndPaint(hwnd, &ps);
		} return 0;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
