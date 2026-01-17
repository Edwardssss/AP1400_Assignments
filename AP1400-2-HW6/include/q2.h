#ifndef Q2_H
#define Q2_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

namespace q2 {
    struct Patient
    {
        std::string name;
        size_t age;
        size_t smokes;
        size_t area_q;
        size_t alkhol;
    };
    inline std::vector<Patient> read_file(std::string filename){
        std::ifstream data_file;
        std::vector<Patient> result;
        data_file.open(filename);
        if (!data_file.is_open()) {
            return result;
        }
        std::string line_data;
        std::vector<std::string> data_vector;
        std::string cell;
        std::getline(data_file, line_data);
        std::getline(data_file, line_data);
        while (std::getline(data_file, line_data)) {
            std::stringstream ss(line_data);
            while (getline(ss, cell, ',')) {
                data_vector.push_back(cell);
            }
            Patient* patient_ptr = new Patient;
            if((data_vector.at(0)[data_vector.at(0).length() - 1]) == 32){
                patient_ptr->name = data_vector.at(0) + data_vector.at(1);
            }
            else{
                patient_ptr->name = data_vector.at(0) + " " + data_vector.at(1);
            }
            patient_ptr->age = std::stoi(data_vector.at(2));
            patient_ptr->smokes = std::stoi(data_vector.at(3));
            patient_ptr->area_q = std::stoi(data_vector.at(4));
            patient_ptr->alkhol = std::stoi(data_vector.at(5));
            data_vector.clear();
            result.push_back(*patient_ptr);
        }
        data_file.close();
        return result;
    }

    inline void sort(std::vector<Patient>& patient_vector){
        std::sort(patient_vector.begin(), patient_vector.end(),
            [](const Patient& a, const Patient& b) {
                return (3 * a.age + 5 * a.smokes + 2 * a.area_q + 4 * a.alkhol) >
                       (3 * b.age + 5 * b.smokes + 2 * b.area_q + 4 * b.alkhol);
            });
    }
}

#endif //Q2_H
