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

#include "resources.h"
#include "utils.h"

// other stuff
#define ID_TRAY_EXIT 6767
#define WM_TRAYICON (WM_USER + 1)

#endif
