#pragma once

#include "structs.h"

int GetCitiesData(Json& config_data, Json& secrets_data, std::vector<CityDataT>& cities_data);
int GetWeatherData(Json& config_data, Json& secrets_data, std::vector<CityDataT>& cities_data, Json& weather_data_json, int city_idx, int& forecast_days);