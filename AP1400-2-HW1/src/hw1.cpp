#include "hw1.h"
#include <cstddef>
#include <vector>
#include <random>
#include <iomanip>
#include <iostream>
#include <math.h>

using algebra::Matrix;

namespace algebra {
Matrix zeros(size_t n, size_t m){
    Matrix result;
    for (size_t i = 0; i < n; ++i) {
        result.push_back(std::vector<double>(m, 0.0));
    }
    return result;
}

Matrix ones(size_t n, size_t m){
    Matrix result;
    for (size_t i = 0; i < n; ++i) {
        result.push_back(std::vector<double>(m, 1.0));
    }
    return result;
}

Matrix random(size_t n, size_t m, double min, double max){
    Matrix result;
    if(min < max){
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dis(min,max);
        std::vector<double> temp(m);
        for (size_t i = 0; i < n; ++i) {
            for(size_t j = 0;j < m;++j){
                temp.at(j) = dis(gen);
            }
            result.push_back(temp);
        }
    }
    else{
        throw std::logic_error("Min value can not be smaller than max value!");
    }
    return result;
}

void show(const Matrix& matrix){
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    if((n != 0) && (m != 0)){
        std::cout << "Matrix show" << std::endl;
        for(size_t i = 0;i < n;++i){
            for(size_t j = 0;j < m;++j){
                std::cout << std::setw(10) << std::setfill(' ') << std::fixed << std::setprecision(3) << matrix.at(i).at(j);
            }
            std::cout << std::endl;
        }
    }
    else{
        throw std::logic_error("Matrix dimensions can not be zero!");
    }
    return;
}

Matrix multiply(const Matrix& matrix, double c){
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    std::vector<double> temp(m);
    for(size_t i = 0;i < n;++i){
        for(size_t j = 0;j < m;++j){
            temp.at(j) = matrix.at(i).at(j) * c;
        }
        result.push_back(temp);
    }
    return result;
}

Matrix multiply(const Matrix& matrix1, const Matrix& matrix2){
    if(matrix1.empty() || matrix2.empty()){
        return Matrix {};
    }
    Matrix result;
    size_t n1 = 0,m1 = 0,n2 = 0,m2 = 0;
    n1 = matrix1.size();
    m1 = matrix1.at(0).size();
    n2 = matrix2.size();
    m2 = matrix2.at(0).size();
    if(m1 == n2){
        std::vector<double> temp(m2);
        for(size_t i = 0;i < n1;++i){
            for(size_t j = 0;j < m2;++j){
                temp.at(j) = 0;
                for(size_t k = 0;k < m1;++k){
                    temp.at(j) += matrix1.at(i).at(k) * matrix2.at(k).at(j);
                }
            }
            result.push_back(temp);
        }
    }
    else{
        throw std::logic_error("Matrix dimensions mismatch!");
    }
    return result;
}


Matrix sum(const Matrix& matrix, double c){
    if(matrix.empty()){
        return Matrix {};
    }
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    std::vector<double> temp(m);
    for(size_t i = 0;i < n;++i){
        for(size_t j = 0;j < m;++j){
            temp.at(j) = matrix.at(i).at(j) + c;
        }
        result.push_back(temp);
    }
    return result;
}

Matrix sum(const Matrix& matrix1, const Matrix& matrix2){
    if(matrix1.empty() || matrix2.empty()){
        if(matrix1.empty() && matrix2.empty()){
            return Matrix {};
        }
        else{
            throw std::logic_error("Matrix dimensions mismatch!");
        }
    }
    Matrix result;
    size_t n1 = 0,m1 = 0,n2 = 0,m2 = 0;
    n1 = matrix1.size();
    m1 = matrix1.at(0).size();
    n2 = matrix2.size();
    m2 = matrix2.at(0).size();
    if((m1 == m2) && (n1 == n2)){
        std::vector<double> temp(m2);
        for(size_t i = 0;i < n1;++i){
            for(size_t j = 0;j < m1;++j){
                temp.at(j) = matrix1.at(i).at(j) + matrix2.at(i).at(j);
            }
            result.push_back(temp);
        }
    }
    else{
        throw std::logic_error("Matrix dimensions mismatch!");
    }
    return result;
}

Matrix transpose(const Matrix& matrix){
    if(matrix.empty()){
        return Matrix {};
    }
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    std::vector<double> temp(n);
    for(size_t i = 0;i < m;++i){
        for(size_t j = 0;j < n;++j){
            temp.at(j) = matrix.at(j).at(i);
        }
        result.push_back(temp);
    }
    return result;
}
Matrix minor(const Matrix& matrix, size_t n, size_t m){
    Matrix result;
    size_t n_dim = 0,m_dim = 0;
    n_dim = matrix.size();
    m_dim = matrix.at(0).size();
    std::vector<double> temp(m_dim - 1);
    bool jump_flag = false;
    for(size_t i = 0;i < n_dim;++i){
        if(i != n){
            for(size_t j = 0;j < m_dim - 1;++j){
                if(j == m){
                    jump_flag = true;
                }
                if(!jump_flag){
                    temp.at(j) = matrix.at(i).at(j);
                }
                else{
                    temp.at(j) = matrix.at(i).at(j + 1);
                }
            }
            result.push_back(temp);
        }
        jump_flag = false;
    }
    return result;
}

double determinant(const Matrix& matrix){
    if(matrix.empty()){
        return 1.0;
    }
    double result = 0.0;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    if(n == m){
        if(n == 1){
            return matrix.at(0).at(0);
        }
        for(size_t i = 0;i < n;++i){
            result += pow(-1,i) * matrix.at(0).at(i) * determinant(minor(matrix,0,i));
        }
    }
    else{
        throw std::logic_error("Input matrix is not square matrix!");
    }
    return result;
}

Matrix inverse(const Matrix& matrix){
    if(matrix.empty()){
        return Matrix {};
    }
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    double det_value = determinant(matrix);
    std::vector<double> temp(m);
    if(det_value != 0.0){
        for(size_t i = 0;i < n;++i){
            for(size_t j = 0;j < m;++j){
                temp.at(j) = pow(-1,i + j) * determinant(minor(matrix,i,j)) / det_value;
            }
            result.push_back(temp);
        }
    }
    else{
        throw std::logic_error("This matrix can not be inversed!");
    }
    return transpose(result);
}

Matrix concatenate(const Matrix& matrix1, const Matrix& matrix2, int axis){
    Matrix result;
    size_t n1 = 0,m1 = 0,n2 = 0,m2 = 0;
    n1 = matrix1.size();
    m1 = matrix1.at(0).size();
    n2 = matrix2.size();
    m2 = matrix2.at(0).size();
    switch(axis){
        case 0:
            if(m1 == m2){
                std::vector<double> temp(m1);
                for(size_t i = 0;i < n1 + n2;++i){
                    for(size_t j = 0;j < m1;++j){
                        if(i < n1){
                            temp.at(j) = matrix1.at(i).at(j);
                        }
                        else{
                            temp.at(j) = matrix2.at(i - n1).at(j);
                        }
                    }
                    result.push_back(temp);
                }
            }
            else{
                throw std::logic_error("Matrix dimensions mismatch!");
            }
            break;
        case 1:
            if(n1 == n2){
                std::vector<double> temp(m1 + m2);
                for(size_t i = 0;i < n1;++i){
                    for(size_t j = 0;j < m1 + m2;++j){
                        if(j < m1){
                            temp.at(j) = matrix1.at(i).at(j);
                        }
                        else{
                            temp.at(j) = matrix2.at(i).at(j - m1);
                        }
                    }
                    result.push_back(temp);
                }
            }
            else{
                throw std::logic_error("Matrix dimensions mismatch!");
            }
            break;
        default:
            throw std::logic_error("Axis input error!");
    }
    return result;
}

Matrix ero_swap(const Matrix& matrix, size_t r1, size_t r2){
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    if((r1 <= n) && (r2 <= n)){
        if(r1 != r2){
            std::vector<double> temp(m);
            for(size_t i = 0;i < n;++i){
                for(size_t j = 0;j < m;++j){
                    if((i != r1) && (i != r2)){
                        temp.at(j) = matrix.at(i).at(j);
                    }
                    else if(i == r1){
                        temp.at(j) = matrix.at(r2).at(j);
                    }
                    else{
                        temp.at(j) = matrix.at(r1).at(j);
                    }
                }
                result.push_back(temp);
            }
        }
        else{
            throw std::logic_error("You can not swap the same row! Program would do nothing.");
        }
    }
    else{
        throw std::logic_error("Out of row range!");
    }
    return result;
}

Matrix ero_multiply(const Matrix& matrix, size_t r, double c){
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    std::vector<double> temp(m);
    if(r < n){
        for(size_t i = 0;i < n;++i){
            for(size_t j = 0;j < m;++j){
                if(i != r){
                    temp.at(j) = matrix.at(i).at(j);
                }
                else{
                    temp.at(j) = matrix.at(i).at(j) * c;
                }
            }
            result.push_back(temp);
        }
    }
    else{
        throw std::logic_error("Out of row range!");
    }
    return result;
}
Matrix ero_sum(const Matrix& matrix, size_t r1, double c, size_t r2){
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    std::vector<double> temp(m);
    if((r1 < n) && (r2 < n)){
        for(size_t i = 0;i < n;++i){
            for(size_t j = 0;j < m;++j){
                if(i != r2){
                    temp.at(j) = matrix.at(i).at(j);
                }
                else{
                    temp.at(j) = matrix.at(r1).at(j) * c + matrix.at(r2).at(j);
                }
            }
            result.push_back(temp);
        }
    }
    else{
        throw std::logic_error("Out of row range!");
    }
    return result;
}

Matrix upper_triangular(const Matrix& matrix){
    if(matrix.empty()){
        return Matrix {};
    }
    Matrix result;
    size_t n = 0,m = 0;
    n = matrix.size();
    m = matrix.at(0).size();
    std::vector<double> temp(m);
    if(n == m){
        for(size_t i = 0;i <n;++i){
            for(size_t j = 0;j < m;++j){
                temp.at(j) = matrix.at(i).at(j);
            }
            result.push_back(temp);
        }
        for(size_t i = 0;i < n;++i){
            if(result.at(i).at(i) != 0.0){
                for(size_t k = i + 1;k < n;++k){
                    result = ero_sum(result,i,-result.at(k).at(i) / result.at(i).at(i),k);
                }
            }
            else{
                size_t swap_row = i;
                for(size_t j = i + 1;j < n;++j){
                    if(result.at(j).at(i) != 0){
                        swap_row = j;
                        break;
                    }
                }
                if(swap_row != i){
                    result = ero_swap(result,i,swap_row);
                    for(size_t k = i + 1;k < n;++k){
                        result = ero_sum(result,i,-result.at(k).at(i) / result.at(i).at(i),k);
                    }
                }
                else{
                    continue;
                }
            }

        }
        return result;
    }
    else{
        throw std::logic_error("Input matrix must be square!");
    }
}

}
