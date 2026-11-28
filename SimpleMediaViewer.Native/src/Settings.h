#pragma once

#include "ImagePlayer.h"
#include <Windows.h>


/// <summary>画像の補間方法をユーザーごとの設定に保存します。</summary>
class Settings final
{
public:
	static LSTATUS LoadImageScalingMode(ImageScalingMode& mode);
	static LSTATUS SaveImageScalingMode(ImageScalingMode mode);
};
