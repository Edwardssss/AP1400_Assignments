#ifndef Q4_H
#define Q4_H

#include <vector>
#include <numeric>

namespace q4 {
    struct Vector2D{
        double x{};
        double y{};

        Vector2D(std::vector<double> input){
            this->x = input.at(0);
            this->y = input.at(1);
        }

        Vector2D(){
            this->x = 0;
            this->y = 0;
        }

        Vector2D(double x_, double y_) {
            x = x_;
            y = y_;
        }
    };

    struct Sensor{
        Vector2D pos;
        double accuracy;

        Sensor(std::vector<std::vector<double>> input){
            this->pos = input.at(0);
            this->accuracy = input.at(1).at(0);
        }

        Sensor(std::vector<double> pos,double acc){
            this->pos = pos;
            this->accuracy = acc;
        }
    };

    inline Vector2D kalman_filter(std::vector<Sensor> sensors){
        double sum_acc = std::accumulate(
            sensors.begin(), sensors.end(), 0.0,
            [](double acc, const Sensor& s){ return acc + s.accuracy; }
        );
        double sum_x = std::accumulate(
            sensors.begin(), sensors.end(), 0.0,
            [](double acc, const Sensor& s){ return acc + s.pos.x * s.accuracy; }
        );
        double sum_y = std::accumulate(
            sensors.begin(), sensors.end(), 0.0,
            [](double acc, const Sensor& s){ return acc + s.pos.y * s.accuracy; }
        );
        if (sum_acc == 0.0) return Vector2D{0, 0};
        return Vector2D{sum_x / sum_acc, sum_y / sum_acc};
    }
}

#endif //Q4_H
