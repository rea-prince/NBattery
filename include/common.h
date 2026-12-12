#ifndef COMMON_H
#define COMMON_H

#ifndef UNICODE
#define UNICODE
#endif

#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <winbase.h>
#include <shellapi.h>
#include <windef.h>


LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#define YOUR_AWESOME_ICON 510
#define YOUR_AWESOME_TITLE 222
#define YOUR_AWESOME_DESCRIPTION 007

#endif
