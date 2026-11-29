#pragma once

#include "ImagePlayer.h"
#include <Windows.h>


/// <summary>ユーザーごとの設定を保存します。</summary>
class Settings final
{
public:
	static LSTATUS LoadImageScalingMode(ImageScalingMode& mode);
	static LSTATUS SaveImageScalingMode(ImageScalingMode mode);
	static LSTATUS LoadWindowBounds(RECT& bounds, bool& found);
	static LSTATUS SaveWindowBounds(const RECT& bounds);
};
