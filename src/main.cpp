#include <array>
#include <chrono>
#include <iostream>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

// ============================================================================
// C++20 Concept: Numeric types
// ============================================================================
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// ============================================================================
// C++20 Function: Calculate sum using ranges
// ============================================================================
template <Numeric T> T calculate_sum(const std::vector<T> &values) {
  T sum{};
  for (auto value : values | std::views::filter([](T v) { return v > 0; })) {
    sum += value;
  }
  return sum;
}

// ============================================================================
// C++20 Structured Binding
// ============================================================================
struct SystemInfo {
  std::string platform;
  std::string compiler;
  std::string build_type;
  int version_major;
  int version_minor;
};

SystemInfo get_system_info() {
  std::string platform;
  std::string compiler;

#if defined(__linux__)
  platform = "Linux";
#if defined(__x86_64__)
  platform += " (x86_64)";
#elif defined(__aarch64__)
  platform += " (ARM64)";
#endif
#elif defined(_WIN32) || defined(_WIN64)
  platform = "Windows (x64)";
#elif defined(__APPLE__)
  platform = "macOS";
#else
  platform = "Unknown";
#endif

#if defined(__clang__)
  compiler = "Clang";
#elif defined(__GNUC__)
  compiler = "GCC";
#elif defined(_MSC_VER)
  compiler = "MSVC";
#else
  compiler = "Unknown";
#endif

  std::string build_type;
#ifdef DEBUG_BUILD
  build_type = "Debug";
#else
  build_type = "Release";
#endif

  return SystemInfo{.platform = platform,
                    .compiler = compiler,
                    .build_type = build_type,
                    .version_major = 1,
                    .version_minor = 0};
}

// ============================================================================
// C++20 Range-based Processing
// ============================================================================
void demonstrate_ranges() {
  std::vector numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  std::cout << "\n=== C++20 Ranges Demo ===\n";
  std::cout << "Original: ";
  for (int n : numbers) {
    std::cout << n << " ";
  }
  std::cout << "\n";

  // Filter even numbers and double them
  auto result = numbers | std::views::filter([](int n) { return n % 2 == 0; }) |
                std::views::transform([](int n) { return n * 2; });

  std::cout << "Filtered (even) and doubled: ";
  for (int n : result) {
    std::cout << n << " ";
  }
  std::cout << "\n";
}

// ============================================================================
// C++20 Spaceship Operator (Three-way Comparison)
// ============================================================================
struct Version {
  int major;
  int minor;

  auto operator<=>(const Version &) const = default;
};

void demonstrate_spaceship_operator() {
  std::cout << "\n=== C++20 Spaceship Operator Demo ===\n";

  Version v1{1, 0};
  Version v2{1, 5};
  Version v3{2, 0};

  std::cout << "v1 (1.0) < v2 (1.5): " << (v1 < v2 ? "true" : "false") << "\n";
  std::cout << "v2 (1.5) < v3 (2.0): " << (v2 < v3 ? "true" : "false") << "\n";
  std::cout << "v1 (1.0) == v1 (1.0): " << (v1 == v1 ? "true" : "false")
            << "\n";
}

// ============================================================================
// Main Entry Point
// ============================================================================
int main() {
  // Use structured binding (C++17/20 feature)
  auto [platform, compiler, build_type, vmajor, vminor] = get_system_info();

  std::cout << "\n╔══════════════════════════════════════════════════════╗\n";
  std::cout << "║    C++20 Cross-Platform Application                    ║\n";
  std::cout << "║    Compiled with CMake + Ninja + Clang/GCC             ║\n";
  std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

  std::cout << "Build Information:\n";
  std::cout << "  Platform:     " << platform << "\n";
  std::cout << "  Compiler:     " << compiler << "\n";
  std::cout << "  Build Type:   " << build_type << "\n";
  std::cout << "  Version:      " << vmajor << "." << vminor << "\n";

  // Get build timestamp
  auto now = std::chrono::system_clock::now();
  auto time = std::chrono::system_clock::to_time_t(now);
  std::cout << "  Built at:     " << std::ctime(&time);

  // C++20 Concept demonstration
  std::cout << "\nC++20 Features Demonstration:\n";

  std::vector<double> values{1.5, 2.3, 3.7, 4.2, 5.9};
  double sum = calculate_sum(values);
  std::cout << "  Concepts (Numeric): Sum of positive values = " << sum << "\n";

  // Ranges demonstration
  demonstrate_ranges();

  // Spaceship operator demonstration
  demonstrate_spaceship_operator();

  // Array demonstration with C++20 features
  std::cout << "\n=== Array Processing ===\n";
  std::array<int, 5> arr{10, 20, 30, 40, 50};
  std::cout << "Array: ";
  for (int val : arr) {
    std::cout << val << " ";
  }
  std::cout << "\n";

  // Calculate and display statistics using std::reduce
  int sum_all = std::reduce(arr.begin(), arr.end(), 0);
  auto avg = sum_all / static_cast<double>(arr.size());
  std::cout << "Sum: " << sum_all << ", Average: " << avg << "\n";

  std::cout << "\n✓ Application completed successfully!\n\n";

  return 0;
}
