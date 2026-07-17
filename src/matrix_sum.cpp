#include <iostream>
#include "matrix_ops.hpp"

int main() {
    std::vector<std::vector<int>> matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    std::cout << "Matrix sum: " << matrixSum(matrix) << std::endl;
    std::cout << "Matrix max: " << matrixMax(matrix) << std::endl;

    return 0;
}
