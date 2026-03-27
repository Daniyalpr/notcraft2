#pragma once

#include "utils/color_dtype.h"
#include <string>

struct WindowConfig {
	int width = 1960;
	int height = 1080;
	std::string title;
	Color backColor;
};

inline WindowConfig windowConf{1960, 1080, "notcraft", Color{0.47f, 0.65f, 1.0f, 1.0f}};
