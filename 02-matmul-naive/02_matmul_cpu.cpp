#include <cstddef>
#include <iostream>
#include <vector>


void matmul_cpu(const std::vector<float>& a, const std::vector<float>& b, std::vector<float>& c, std::size_t m, std::size_t k, std::size_t n) {
    for (std::size_t i = 0; i < m; i++) {
        for (std::size_t j = 0; j < n; j++) {
            float s = 0.0f;
            for (std::size_t p = 0; p < k; p++) {
                s += a[i * k + p] * b[p * n + j];
            }
            c[i * n + j] = s;
        }
    }
}

int main() {
    constexpr std::size_t M = 2;
    constexpr std::size_t K = 3;
    constexpr std::size_t N = 2;

    std::vector<float> a = {1, 2, 3,
                            4, 5, 6};   // 2 x 3
    std::vector<float> b = {1, 0,
                            0, 1,
                            1, 1};
    std::vector<float> c(M * N);

    matmul_cpu(a, b, c, M, K, N);

    for (std::size_t i = 0; i < M; i++) {
        for (std::size_t j = 0; j < N; j++) {
            std::cout << c[i * N + j] << " ";
        }
        std::cout << "\n";
    }

    return 0;
}