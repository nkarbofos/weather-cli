#include "WindowDraw.h"


const std::vector<std::string> day_time = {"Morning","Afternoon","Evening","Night"};
const std::vector<std::string> week_days_abb = {"Su","Mo","Tu","We","Th","Fr","Sa"};
const std::vector<std::string> months_abb = {"Jan","Feb","Mar","Apr","May","June","July","Aug","Sept","Oct","Nov","Dec"};
const std::vector<std::string> direct_abb = {"N","NE","E","SE","S","SW","W","NW"};
const int DayDataHeight = 10;

void DrawDate(int window_width, int window_height, int day, int scroll_shift)
{
    time_t theTime = time(NULL) + day * 24 * 60 * 60;
    struct tm *cur_time = localtime(&theTime);
    
    std::string cur_date_str = "|" + week_days_abb[cur_time->tm_wday] + ", " + months_abb[1] + " " + std::to_string(cur_time->tm_mday) + "|";
    for(int i = 0; i < cur_date_str.length(); ++i) {
        mvprintw(day * DayDataHeight + 1 - scroll_shift, (window_width - cur_date_str.length()) / 2 + i, "-");
    }
    for(int i = 0; i < window_width; ++i) {
        mvprintw(day * DayDataHeight + 2 - scroll_shift, i, "-");
    }
    mvprintw(day * DayDataHeight + 2 - scroll_shift, (window_width - cur_date_str.length()) / 2, "%s", cur_date_str.c_str());
    for(int i = 0; i < cur_date_str.length(); ++i) {
        mvprintw(day * DayDataHeight + 3 - scroll_shift, (window_width - cur_date_str.length()) / 2 + i, "-");
    }
}

void DrawDayTimes(int window_width, int window_height, int day, int scroll_shift)
{
    for(int i = 0; i < 4; ++i) {
        mvprintw(day * DayDataHeight + 3 - scroll_shift, (window_width / 4) * i, "|");
        mvprintw(day * DayDataHeight + 3 - scroll_shift, (window_width / 4) * i + (window_width / 4 - day_time[i].length()) / 2, "%s", day_time[i].c_str());
    }
    mvprintw(day * DayDataHeight + 3 - scroll_shift, window_width - 1, "|");
    for(int i = 0; i < window_width; ++i) {
        mvprintw(day * DayDataHeight + 4 - scroll_shift, i, "-");
    }
}

void DrawPict(int window_width, int window_height, int day, std::string file_pict_name, int offset, int scroll_shift)
{
    std::ifstream file_pict("../weather_ascii/" + file_pict_name);
    std::string weather_pict;
    for(int i = 0; getline(file_pict, weather_pict); ++i) {
        mvprintw(day * DayDataHeight + 6 + i - scroll_shift, offset * (window_width / 4) + 1, "%s", weather_pict.c_str());
    }
    file_pict.close();
}

void DrawInfo(ForecastT& forecast, int window_width, int window_height, int day, int offset, int scroll_shift)
{
    WeatherDataT* shortcut = &(forecast.city_data.days[day].weather_data[offset]);
    mvprintw(day * DayDataHeight + 6 - scroll_shift, offset * (window_width / 4) + 14, "%i(%i)°C", shortcut->temp, shortcut->appar_temp);
    int sector_size = 360 / direct_abb.size();
    int wind_dir_turned = ((int)(shortcut->wind_dir) + sector_size / 2) % 360;
    mvprintw(day * DayDataHeight + 7 - scroll_shift, offset * (window_width / 4) + 14, "%s %i-%i km/h", direct_abb[wind_dir_turned / sector_size].c_str(), shortcut->wind_speed, shortcut->wind_max_speed);
    mvprintw(day * DayDataHeight + 8 - scroll_shift, offset * (window_width / 4) + 14, "%i km/h", shortcut->vis);
    mvprintw(day * DayDataHeight + 9 - scroll_shift, offset * (window_width / 4) + 14, "%.1f mm | %i%%", shortcut->prec, shortcut->prec_prob);
}

void DrawDay(ForecastT& forecast, int window_width, int window_height, int day, int scroll_shift)
{
    DrawDate(window_width, window_height, day, scroll_shift);
    DrawDayTimes(window_width, window_height, day, scroll_shift);
    for(int offset = 0; offset < 4; ++offset) {
        std::string file_pict_name = "";
        std::string weather_type_name = "";
        WeatherDataT* shortcut = &(forecast.city_data.days[day].weather_data[offset]);
        switch(shortcut->weather_type) {
            case WeatherType::CLEAR:
                file_pict_name = "clear.txt";
                weather_type_name = "Clear";
                break;
            case WeatherType::CLOUDY:
                file_pict_name = "cloudy.txt";
                weather_type_name = "Cloudy";
                break;
            case WeatherType::FOG:
                file_pict_name = "fog.txt";
                weather_type_name = "Fog";
                break;
            case WeatherType::DRIZZLE:
                file_pict_name = "drizzle.txt";
                weather_type_name = "Drizzle";
                break;
            case WeatherType::FREEZING_DRIZZLE:
                file_pict_name = "freezing_drizzle.txt";
                weather_type_name = "Freezing drizzle";
                break;
            case WeatherType::RAIN:
                file_pict_name = "rain.txt";
                weather_type_name = "Rain";
                break;
            case WeatherType::FREEZING_RAIN:
                file_pict_name = "freezing_rain.txt";
                weather_type_name = "Freezing rain";
                break;
            case WeatherType::SNOW_FALL:
                file_pict_name = "snow_fall.txt";
                weather_type_name = "Snow fall";
                break;
            case WeatherType::SNOW_GRAINS:
                file_pict_name = "snow_grains.txt";
                weather_type_name = "Snow grains";
                break;
            case WeatherType::RAIN_SHOWERS:
                file_pict_name = "rain_showers.txt";
                weather_type_name = "Rain showers";
                break;
            case WeatherType::SNOW_SHOWERS:
                file_pict_name = "snow_showers.txt";
                weather_type_name = "Snow showers";
                break;
            case WeatherType::THUNDERSTORM:
                file_pict_name = "thunderstorm.txt";
                weather_type_name = "Thunderstorm";
                break;
            case WeatherType::THUNDERSTORM_HAIL:
                file_pict_name = "thunderstorm_hail.txt";
                weather_type_name = "Thunderstorm hail";
                break;
        }
        mvprintw(day * DayDataHeight + 5 - scroll_shift, offset * (window_width / 4) + (window_width / 4 - weather_type_name.length()) / 2, "%s", weather_type_name.c_str());
        DrawPict(window_width, window_height, day, file_pict_name, offset, scroll_shift);
        DrawInfo(forecast, window_width, window_height, day, offset, scroll_shift);
    }
}

void DrawWindow(ForecastT& forecast, int forecast_days, int& scroll_shift)
{
    scroll_shift = std::min(std::max(scroll_shift, 0), forecast_days * DayDataHeight - 1);

    int window_height, window_width;
    getmaxyx(stdscr, window_height, window_width);
    window_width -= window_width % 4;
    
    std::string city_str = forecast.city_data.city + ", " + forecast.city_data.country;
    mvprintw(-scroll_shift, (window_width - city_str.length()) / 2, "%s", city_str.c_str());
    for(int day = 0; day < forecast_days; ++day) {
        DrawDay(forecast, window_width, window_height, day, scroll_shift);
    }
    refresh();
}

void DrawTechnicalScreen(int status_code)
{
    int window_height, window_width;
    getmaxyx(stdscr, window_height, window_width);
    window_width -= window_width % 4;
    std::string status_str = "";
    switch(status_code) {
        case 0:
            status_str = "Loading...";
            mvprintw(window_height / 2, (window_width - status_str.length()) / 2, "%s", status_str.c_str());
            break;
        case -1:
            status_str = "No internet connection:(";
            mvprintw(window_height / 2, (window_width - status_str.length()) / 2, "%s", status_str.c_str());
            status_str = "Press R to refresh";
            mvprintw(window_height / 2 + 1, (window_width - status_str.length()) / 2, "%s", status_str.c_str());
            break;
        case -2:
            status_str = "Error: in <config.json> one of the cities is invalid";
            mvprintw(window_height / 2, (window_width - status_str.length()) / 2, "%s", status_str.c_str());
            status_str = "Press ESC to quit";
            mvprintw(window_height / 2 + 1, (window_width - status_str.length()) / 2, "%s", status_str.c_str());
            break;
        case -3:
            status_str = "Error: <config.json> has no or invalid parameters";
            mvprintw(window_height / 2, (window_width - status_str.length()) / 2, "%s", status_str.c_str());
            status_str = "Press ESC to quit";
            mvprintw(window_height / 2 + 1, (window_width - status_str.length()) / 2, "%s", status_str.c_str());
            break;
    }
}