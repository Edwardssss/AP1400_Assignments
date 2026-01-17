#ifndef Q1_H
#define Q1_H

#include <cmath>

namespace q1 {
    template<typename Func>
    double gradient_descent(double begin_value, double step, Func func) {
        double result = begin_value;
        double eps = 1e-6;
        int max_iter = 10000;
        for (int i = 0; i < max_iter; ++i) {
            double derivative = (func(result + eps) - func(result - eps)) / (2 * eps);
            if (std::abs(derivative) < eps){
                break;
            }
            result -= step * derivative;
        }
        return result;
    }

    template<typename T, typename Func>
    double gradient_descent(double begin_value, double step) {
        Func func;
        return gradient_descent(begin_value, step, func);
    }
}

#endif //Q1_H
