#include <iostream>
#include <vector>
#include <algorithm>

int matrixSum(const std::vector<std::vector<int>>& matrix) {
    int sum = 0;
    for (const auto& row : matrix) {
        for (int val : row) {
            sum += val;
        }
    }
    return sum;
}

int matrixMax(const std::vector<std::vector<int>>& matrix) {
    int maxVal = matrix[0][0];
    for (const auto& row : matrix) {
        for (int val : row) {
            maxVal = std::max(maxVal, val);
        }
    }
    return maxVal;
}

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
this line is intentionally broken syntax
