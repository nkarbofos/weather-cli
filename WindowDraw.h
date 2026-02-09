#pragma once

#include "structs.h"

void DrawDate(int window_width, int window_height, int day, int scroll_shift);
void DrawDayTimes(int window_width, int window_height, int day, int scroll_shift);
void DrawPict(int window_width, int window_height, int day, std::string file_pict_name, int offset, int scroll_shift);
void DrawInfo(ForecastT& forecast, int window_width, int window_height, int day, int offset, int scroll_shift);
void DrawDay(ForecastT& forecast, int window_width, int window_height, int day, int scroll_shift);
void DrawWindow(ForecastT& forecast, int forecast_days, int& scroll_shift);
void DrawTechnicalScreen(int status_code);