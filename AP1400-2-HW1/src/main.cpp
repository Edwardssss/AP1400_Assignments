
#include <iostream>
#include <gtest/gtest.h>
#include "hw1.h"

int main(int argc, char **argv)
{
    if (false) // make false to run unit-tests
    {
        // debug section
        algebra::Matrix matrix{algebra::random(3, 5, -2, 5)};
        algebra::Matrix transpose = algebra::transpose(matrix);
        algebra::show(matrix);
        algebra::show(transpose);
        std::cout << algebra::transpose(algebra::Matrix{}).empty() << std::endl;
    }
    else
    {
        ::testing::InitGoogleTest(&argc, argv);
        std::cout << "RUNNING TESTS ..." << std::endl;
        int ret{RUN_ALL_TESTS()};
        if (!ret)
            std::cout << "<<<SUCCESS>>>" << std::endl;
        else
            std::cout << "FAILED" << std::endl;
    }
    return 0;
}
