#include "JsonConvert.h"


int GetCitiesData(Json& config_data, Json& secrets_data, std::vector<CityDataT>& cities_data)
{
    for(int city_idx = 0; city_idx < config_data["cities"].size(); ++city_idx) {
        cpr::Response city_data_str;
        city_data_str.status_code = 0;
        city_data_str = cpr::Get(cpr::Url{secrets_data["city_data_url"]},
                        cpr::Header{{"X-Api-Key", secrets_data["X-Api-Key"]}},
                        cpr::Parameters{{"name", config_data["cities"][city_idx]}});
        if (city_data_str.status_code != 200) {
            return -1;
        }
        Json city_data_json = Json::parse(city_data_str.text);
        if(city_data_json.empty()) {
            return -2;
        }

        CityDataT city_data;
        city_data.city = city_data_json[0]["name"];
        city_data.country = city_data_json[0]["country"];
        city_data.latitude = city_data_json[0]["latitude"];
        city_data.longitude = city_data_json[0]["longitude"];
        cities_data.push_back(city_data);
    }

    return 0;
}

int GetWeatherData(Json& config_data, Json& secrets_data, std::vector<CityDataT>& cities_data, Json& weather_data_json, int city_idx, int& forecast_days)
{
    forecast_days = std::min(std::max(forecast_days, 0), 10);
    cpr::Response weather_str = cpr::Get(cpr::Url{secrets_data["weather_data_url"]},
                                cpr::Parameters{{"X-Api-Key", secrets_data["X-Api-Key"]},
                                                {"latitude", std::to_string(cities_data[city_idx].latitude)},
                                                {"longitude", std::to_string(cities_data[city_idx].longitude)},
                                                {"forecast_days", std::to_string(forecast_days)},
                                                {"hourly", "weather_code"},
                                                {"hourly", "temperature_2m"},
                                                {"hourly", "apparent_temperature"},
                                                {"hourly", "wind_direction_10m"},
                                                {"hourly", "wind_speed_10m"},
                                                {"hourly", "wind_gusts_10m"},
                                                {"hourly", "visibility"},
                                                {"hourly", "precipitation"},
                                                {"hourly", "precipitation_probability"}});
    if (weather_str.status_code != 200) {
        return -1;
    }
    weather_data_json = Json::parse(weather_str.text);

    return 0;
}