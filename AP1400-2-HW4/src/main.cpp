#include <iostream>
#include <gtest/gtest.h>
#include "shared_ptr.h"
#include "unique_ptr.hpp"
#include "shared_ptr.hpp"

int main(int argc, char **argv)
{
    if (false) // make false to run unit-tests
    {
        // debug section
        SharedPtr<std::string> ptr1{make_shared<std::string>("hello world!")};
        {
            {
                SharedPtr<std::string> ptr2{ptr1};
                EXPECT_EQ(ptr1.use_count(), 2);
                EXPECT_EQ(ptr2.use_count(), 2);
            }
            EXPECT_EQ(ptr1.use_count(), 1);
            SharedPtr<std::string> ptr3{ptr1};
            EXPECT_EQ(ptr1.use_count(), 2);
            EXPECT_EQ(ptr3.use_count(), 2);
        }
        EXPECT_EQ(ptr1.use_count(), 1);
        ptr1.~SharedPtr();
        EXPECT_EQ(ptr1.use_count(), 0);
        EXPECT_EQ(ptr1.get(), nullptr);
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
