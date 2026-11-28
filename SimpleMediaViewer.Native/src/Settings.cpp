#include "Settings.h"

#pragma comment(lib, "Advapi32.lib")

namespace
{
	constexpr wchar_t SETTINGS_KEY[] = L"Software\\TeaSoundProject\\SimpleMediaViewer";
	constexpr wchar_t SCALING_MODE_VALUE[] = L"ImageScalingMode";
	constexpr DWORD NEAREST_NEIGHBOR = 0;
	constexpr DWORD BILINEAR = 1;
	constexpr DWORD BICUBIC = 2;
}


/// <summary>
/// 保存された画像の補間方法を読み込みます。設定がない場合は初期値を使用します。
/// </summary>
LSTATUS Settings::LoadImageScalingMode(ImageScalingMode& mode)
{
	DWORD value = 0;
	DWORD size = sizeof(value);
	const LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, SETTINGS_KEY, SCALING_MODE_VALUE,
		RRF_RT_REG_DWORD, nullptr, &value, &size);
	if (status == ERROR_FILE_NOT_FOUND)
	{
		mode = ImageScalingMode::Bilinear;
		return ERROR_SUCCESS;
	}
	if (status != ERROR_SUCCESS)
	{
		return status;
	}
	if (size != sizeof(value))
	{
		return ERROR_INVALID_DATA;
	}
	switch (value)
	{
	case NEAREST_NEIGHBOR:
		mode = ImageScalingMode::NearestNeighbor;
		return ERROR_SUCCESS;
	case BILINEAR:
		mode = ImageScalingMode::Bilinear;
		return ERROR_SUCCESS;
	case BICUBIC:
		mode = ImageScalingMode::Bicubic;
		return ERROR_SUCCESS;
	default:
		return ERROR_INVALID_DATA;
	}
}


/// <summary>
/// 画像の補間方法を保存します。
/// </summary>
LSTATUS Settings::SaveImageScalingMode(ImageScalingMode mode)
{
	DWORD value = 0;
	switch (mode)
	{
	case ImageScalingMode::NearestNeighbor:
		value = NEAREST_NEIGHBOR;
		break;
	case ImageScalingMode::Bilinear:
		value = BILINEAR;
		break;
	case ImageScalingMode::Bicubic:
		value = BICUBIC;
		break;
	default:
		return ERROR_INVALID_PARAMETER;
	}

	HKEY key = nullptr;
	const LSTATUS createStatus = RegCreateKeyExW(HKEY_CURRENT_USER, SETTINGS_KEY, 0, nullptr,
		REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, nullptr, &key, nullptr);
	if (createStatus != ERROR_SUCCESS)
	{
		return createStatus;
	}
	const LSTATUS status = RegSetValueExW(key, SCALING_MODE_VALUE, 0, REG_DWORD,
		reinterpret_cast<const BYTE*>(&value), sizeof(value));
	RegCloseKey(key);
	return status;
}
