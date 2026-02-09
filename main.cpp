#include "structs.h"

#include "WindowDraw.h"
#include "JsonConvert.h"

const int MinRefreshSec = 5;

void ForecastT::SetWeatherData(const Json& weather_data_json, int day_idx, int time_idx) {
    int step = 24 / 4;
    int time = day_idx * 24 + time_idx * step + step / 2;
    WeatherDataT* weather_data = &(city_data.days[day_idx].weather_data[time_idx]);

    switch((int)(weather_data_json["hourly"]["weather_code"][time])) {
        case 0:
            weather_data->weather_type = WeatherType::CLEAR;
            break;
        case 1:
        case 2:
        case 3:
            weather_data->weather_type = WeatherType::CLOUDY;
            break;
        case 45:
        case 48:
            weather_data->weather_type = WeatherType::FOG;
            break;
        case 51:
        case 53:
        case 55:
            weather_data->weather_type = WeatherType::DRIZZLE;
            break;
        case 56:
        case 57:
            weather_data->weather_type = WeatherType::FREEZING_DRIZZLE;
            break;
        case 61:
        case 63:
        case 65:
            weather_data->weather_type = WeatherType::RAIN;
            break;
        case 66:
        case 67:
            weather_data->weather_type = WeatherType::FREEZING_RAIN;
            break;
        case 71:
        case 73:
        case 75:
            weather_data->weather_type = WeatherType::SNOW_FALL;
            break;
        case 77:
            weather_data->weather_type = WeatherType::SNOW_GRAINS;
            break;
        case 80:
        case 81:
        case 82:
            weather_data->weather_type = WeatherType::RAIN_SHOWERS;
            break;
        case 85:
        case 86:
            weather_data->weather_type = WeatherType::SNOW_SHOWERS;
            break;
        case 95:
            weather_data->weather_type = WeatherType::THUNDERSTORM;
            break;
        case 96:
        case 99:
            weather_data->weather_type = WeatherType::THUNDERSTORM_HAIL;
            break;
    }
    weather_data->temp = weather_data_json["hourly"]["temperature_2m"][time];
    weather_data->appar_temp = weather_data_json["hourly"]["apparent_temperature"][time];
    weather_data->wind_dir = weather_data_json["hourly"]["wind_direction_10m"][time];
    weather_data->wind_speed = weather_data_json["hourly"]["wind_speed_10m"][time];
    weather_data->wind_max_speed = weather_data_json["hourly"]["wind_gusts_10m"][time];
    weather_data->vis = weather_data_json["hourly"]["visibility"][time];
    weather_data->prec = weather_data_json["hourly"]["precipitation"][time];
    weather_data->prec_prob = weather_data_json["hourly"]["precipitation_probability"][time];

    weather_data->vis /= 1000;
}

ForecastT::ForecastT(const Json& weather_data_json, CityDataT& city_info, int days_num)
{
    city_data.city = city_info.city;
    city_data.country = city_info.country;
    for(int day_idx = 0; day_idx < days_num; ++day_idx) {
        DayDataT day_temp;
        city_data.days.push_back(day_temp);
        for(int time_idx = 0; time_idx < 4; ++time_idx) {
            WeatherDataT weather_temp;
            city_data.days[day_idx].weather_data.push_back(weather_temp);
            SetWeatherData(weather_data_json, day_idx, time_idx);
        }
    }
}

void GetJsonFileData(std::string file_name, Json& data)
{
    std::ifstream file("../" + file_name);
    std::stringstream str;
    str << file.rdbuf();
    file.close();
    data = Json::parse(str.str());
}

int TrackStatus(int status_code)
{
    if(status_code == 0) {
        return 0;
    }
    clear();
    DrawTechnicalScreen(status_code);
    while(true) {
        int symb = getch();
        if(symb == 27) {
            return -1;
        } else if((symb == -1 || symb == 'r') && status_code == -1) {
            clear();
            return -2;
        }
    }
}

int main(int argc, char** argv)
{
    initscr();
    noecho();
    curs_set(0);
    timeout(-1);
    TrackStatus(0);

    Json config_data;
    GetJsonFileData("config.json", config_data);
    if(!config_data.contains("cities") || !config_data.contains("refresh_rate_sec") || !config_data.contains("forecast_days")) {
        TrackStatus(-3);
        endwin();
        return 0;
    }
    config_data["refresh_rate_sec"] = std::max((int)(config_data["refresh_rate_sec"]), MinRefreshSec);
    config_data["forecast_days"] = std::max((int)(config_data["forecast_days"]), 0);
    Json secrets_data;
    GetJsonFileData("secrets.json", secrets_data);

    int forecast_days = config_data["forecast_days"];
    int city_idx = 0;
    int scroll_shift = 0;
    
    std::vector<CityDataT> cities_data;
    while(true) {
        clear();
        int status_code = TrackStatus(GetCitiesData(config_data, secrets_data, cities_data));
        if(status_code == 0) {
            break;
        }
        else if(status_code == -1) {
            endwin();
            return 0;
        }
    }
    
    timeout((int)(config_data["refresh_rate_sec"]) * 1000);
    while(true) {
        clear();
        Json weather_data_json;
        int status_code = TrackStatus(GetWeatherData(config_data, secrets_data, cities_data, weather_data_json, city_idx, forecast_days));
        if(status_code == -1) {
            endwin();
            return 0;
        } else if(status_code == -2) {
            continue;
        }

        ForecastT forecast(weather_data_json, cities_data[city_idx], forecast_days);
        DrawWindow(forecast, forecast_days, scroll_shift);

        while(true) {
            int symb = getch();
            mvprintw(0, 0, "%s", ("<" + std::to_string(symb) + ">").c_str());
            bool _refresh = false;
            bool _move_window = false;
            switch(symb) {
                case -1:
                case 'r':
                    _refresh = true;
                    break;
                case 27:
                    endwin();
                    return 0;
                case '+':
                    ++forecast_days;
                    _refresh = true;
                    break;
                case '-':
                    --forecast_days;
                    _refresh = true;
                    break;
                case 'n':
                    ++city_idx;
                    _refresh = true;
                    break;
                case 'p':
                    --city_idx;
                    _refresh = true;
                    break;
                case 'w':
                    --scroll_shift;
                    _move_window = true;
                    break;
                case 's':
                    ++scroll_shift;
                    _move_window = true;
                    break;
            }
            if(_move_window) {
                clear();
                DrawWindow(forecast, forecast_days, scroll_shift);
            }
            if(_refresh) {
                city_idx = (city_idx + config_data["cities"].size()) % config_data["cities"].size();
                break;
            }
        }
    }
}