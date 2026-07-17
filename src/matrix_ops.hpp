#pragma once
#include <vector>
#include <algorithm>

inline int matrixSum(const std::vector<std::vector<int>>& matrix) {
    int sum = 0;
    for (const auto& row : matrix) {
        for (int val : row) {
            sum += val;
        }
    }
    return sum;
}

inline int matrixMax(const std::vector<std::vector<int>>& matrix) {
    int maxVal = matrix[0][0];
    for (const auto& row : matrix) {
        for (int val : row) {
            maxVal = std::max(maxVal, val);
        }
    }
    return maxVal;
}
