#include <gtest/gtest.h>
#include "matrix_ops.hpp"

TEST(MatrixSumTest, BasicSum) {
    std::vector<std::vector<int>> matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    EXPECT_EQ(matrixSum(matrix), 45);
}

TEST(MatrixSumTest, SingleElement) {
    std::vector<std::vector<int>> matrix = {{42}};
    EXPECT_EQ(matrixSum(matrix), 42);
}

TEST(MatrixMaxTest, BasicMax) {
    std::vector<std::vector<int>> matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    EXPECT_EQ(matrixMax(matrix), 9);
}

TEST(MatrixMaxTest, NegativeNumbers) {
    std::vector<std::vector<int>> matrix = {
        {-5, -2, -8},
        {-1, -9, -3}
    };
    EXPECT_EQ(matrixMax(matrix), -1);
}
