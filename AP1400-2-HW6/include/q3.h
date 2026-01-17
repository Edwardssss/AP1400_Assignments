#ifndef Q3_H
#define Q3_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <queue>
#include <regex>
#include <numeric>

namespace q3 {
    struct Flight
    {
        std::string flight_number;
        size_t duration;
        size_t connections;
        size_t connection_times;
        size_t price;

        bool operator<(const Flight& other) const{
            return (this->duration + this->connection_times + this->price * 3) > \
                   (other.duration + other.connection_times + other.price * 3);
        }
    };

    inline std::string trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t\n\r");
        size_t end = str.find_last_not_of(" \t\n\r");
        if (start == std::string::npos) return "";
        return str.substr(start, end - start + 1);
    }

    inline size_t parse_time_to_minutes(const std::string& time_str) {
        std::regex hour_regex(R"((\d+)h)");
        std::regex min_regex(R"((\d+)m)");
        std::smatch match;
        size_t hours = 0, minutes = 0;
        if (std::regex_search(time_str, match, hour_regex)) {
            hours = std::stoi(match[1]);
        }
        if (std::regex_search(time_str, match, min_regex)) {
            minutes = std::stoi(match[1]);
        }
        return hours * 60 + minutes;
    }

    inline size_t parse_connection_times(const std::string& times_str) {
        std::vector<std::string> times;
        std::stringstream ss(times_str);
        std::string time;
        while (std::getline(ss, time, ',')) {
            times.push_back(time);
        }
        return std::accumulate(times.begin(), times.end(), size_t(0),
            [](size_t sum, const std::string& t) { return sum + parse_time_to_minutes(t); });
    }

    inline std::priority_queue<Flight> gather_flights(std::string file_name){
        std::ifstream data_file;
        std::priority_queue<Flight> result;
        data_file.open(file_name);
        if (!data_file.is_open()) {
            return result;
        }
        std::string line_data;
        std::vector<std::string> data_vector;
        std::string cell;
        std::string data;
        std::string final_data;
        while (std::getline(data_file, line_data)) {
            std::stringstream ss(line_data);
            while (std::getline(ss, cell, '-')) {
                std::stringstream ss_temp(cell);
                while (std::getline(ss_temp,data,':')){
                    data_vector.push_back(data);
                }
            }
            Flight* flight_ptr = new Flight;
            flight_ptr->flight_number = trim(data_vector.at(2));
            flight_ptr->duration = parse_time_to_minutes(trim(data_vector.at(4)));
            flight_ptr->connections = std::stoi(trim(data_vector.at(6)));
            flight_ptr->connection_times = parse_connection_times(trim(data_vector.at(8)));
            flight_ptr->price = std::stoi(trim(data_vector.at(10)));
            data_vector.clear();
            result.push(*flight_ptr);
        }
        data_file.close();
        return result;
    }
}

#endif //Q3_H
