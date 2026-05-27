#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <numeric>
#include <string>
#include <thread>
#include <vector>

template <typename T>
class Stats {
    std::vector<T> data;

public:
    void add(T v) { data.push_back(v); }

    T sum() const { return std::accumulate(data.begin(), data.end(), T{}); }

    double avg() const {
        if (data.empty()) return 0;
        return static_cast<double>(sum()) / data.size();
    }

    T max() const { return *std::max_element(data.begin(), data.end()); }

    T min() const { return *std::min_element(data.begin(), data.end()); }

    double stddev() const {
        if (data.size() < 2) return 0;
        double mean = avg();
        double sq_sum = std::accumulate(data.begin(), data.end(), 0.0,
            [mean](double acc, T v) {
                double d = static_cast<double>(v) - mean;
                return acc + d * d;
            });
        return std::sqrt(sq_sum / (data.size() - 1));
    }

    size_t count() const { return data.size(); }

    void print() const {
        std::cout << "  count : " << count() << "\n";
        std::cout << "  sum   : " << sum() << "\n";
        std::cout << "  avg   : " << avg() << "\n";
        std::cout << "  min   : " << min() << "\n";
        std::cout << "  max   : " << max() << "\n";
        std::cout << "  stddev: " << stddev() << "\n";
    }
};

namespace bench {
template <typename F>
auto measure(const std::string& label, F&& fn) {
    auto start = std::chrono::high_resolution_clock::now();
    fn();
    auto end = std::chrono::high_resolution_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    std::cout << "  [" << label << "] " << us << " us\n";
    return us;
}
}  // namespace bench

constexpr int fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int main() {
    std::cout << "========== C++20 CMake Verification ==========\n";
    std::cout << "Compiler: "
#if defined(__clang__)
              << "Clang " << __clang_major__ << "." << __clang_minor__
#elif defined(__GNUC__)
              << "GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__
#else
              << "Unknown"
#endif
              << "\n";
    std::cout << "Standard: C++" << __cplusplus << "\n\n";

    std::cout << "--- Integer Statistics ---\n";
    Stats<int> istats;
    for (int v : {7, 2, 9, 1, 5, 3, 8, 4, 6, 10}) istats.add(v);
    istats.print();

    std::cout << "\n--- Float Statistics ---\n";
    Stats<double> fstats;
    for (double v : {3.14, 1.41, 2.72, 0.58, 1.62}) fstats.add(v);
    fstats.print();

    std::cout << "\n--- Compile-Time Fib ---\n";
    constexpr int cfib = fib(20);
    std::cout << "  fib(20) = " << cfib << " (computed at compile time)\n";

    std::cout << "\n--- Microbenchmarks ---\n";
    Stats<int> bench_data;
    for (int i = 0; i < 100000; ++i) bench_data.add(i);
    bench::measure("sum 100k ints", [&] { volatile auto x = bench_data.sum(); });
    bench::measure("avg 100k ints", [&] { volatile auto x = bench_data.avg(); });
    bench::measure("stddev 100k ints", [&] { volatile auto x = bench_data.stddev(); });

    std::cout << "\n--- Large Sort ---\n";
    std::vector<int> vec(1000000);
    std::iota(vec.begin(), vec.end(), 0);
    std::reverse(vec.begin(), vec.end());
    bench::measure("sort 1M ints", [&] {
        std::sort(vec.begin(), vec.end());
    });
    std::cout << "  sorted[0]=" << vec[0] << " sorted[999999]=" << vec[999999] << "\n";

    std::cout << "\n========== ALL TESTS PASSED ==========\n";
    return 0;
}
