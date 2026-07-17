#include <iostream>
#include <vector>

int matrixSum(const std::vector<std::vector<int>>& matrix) {
    int sum = 0;
    for (const auto& row : matrix) {
        for (int val : row) {
            sum += val;
        }
    }
    return sum;
}

int main() {
    std::vector<std::vector<int>> matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int total = matrixSum(matrix);
    std::cout << "Matrix sum: " << total << std::endl;

    return 0;
}
