#pragma once

#include <Windows.h>

#define REV_SETTINGS_SUBKEY    L"Software\\Revived"
#define REV_SETTING_RUNTIME    L"RuntimePreference"
#define REV_SETTING_BASE       L"MetaHorizonPath"
#define REV_SETTING_LIBRARY    L"GamesLibraryPath"
#define REV_SETTING_ACCENT     L"AccentColor"
#define REV_SETTING_BORDER     L"BorderColor"
#define REV_SETTING_BACKGROUND L"BackgroundColor"

#define REV_DEFAULT_ACCENT     L"#1CC4F7"
#define REV_DEFAULT_BORDER     L"#B4DFF7"
#define REV_DEFAULT_BACKGROUND L"#0E1A2B"

#define REV_RUNTIME_OPENVR    L"OpenVR"
#define REV_RUNTIME_OPENXR    L"OpenXR"

// The runtime Revived uses until the user saves a preference: OpenXR if this returns true, OpenVR otherwise
inline bool IsOpenXRRuntimeInstalled()
{
	HKEY key;
	LONG error = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Khronos\\OpenXR\\1", 0, KEY_READ, &key);
	if (error != ERROR_SUCCESS)
		return false;
	DWORD type, size = 0;
	error = RegQueryValueExW(key, L"ActiveRuntime", nullptr, &type, nullptr, &size);
	RegCloseKey(key);
	return error == ERROR_SUCCESS && type == REG_SZ && size > 0;
}
