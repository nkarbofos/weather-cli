#pragma once

#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include <cpr/cpr.h>
#include <ncurses.h>
#include <nlohmann/json.hpp>


using Json = nlohmann::json;

static const int INF = 10000;

enum class WeatherType {
    CLEAR,
    CLOUDY,
    FOG,
    DRIZZLE,
    FREEZING_DRIZZLE,
    RAIN,
    FREEZING_RAIN,
    SNOW_FALL,
    SNOW_GRAINS,
    RAIN_SHOWERS,
    SNOW_SHOWERS,
    THUNDERSTORM,
    THUNDERSTORM_HAIL,
    NONE
};

struct WeatherDataT {
    WeatherType weather_type = WeatherType::NONE;
    int temp = INF;
    int appar_temp = INF;
    int wind_dir = INF;
    int wind_speed = INF;
    int wind_max_speed = INF;
    int vis = INF;
    float prec = INF;
    int prec_prob = INF;
};

struct DayDataT {
    int week_day;
    int month_day;
    int month;
    std::vector<WeatherDataT> weather_data;
};

struct CityDataT {
    std::string city;
    std::string country;
    float latitude;
    float longitude;
    std::vector<DayDataT> days;
};

class ForecastT {
public:
    ForecastT(const Json& weather_data_json, CityDataT& city_info, int days_num);
    CityDataT city_data;
private:
    void SetWeatherData(const Json& weather_data_json, int day_idx, int time_idx);
};

