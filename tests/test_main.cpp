#include "test_support.hpp"
#include <exception>
std::vector<TestCase>& test_cases() { static std::vector<TestCase> tests; return tests; }
int main() {
    int failed = 0;
    for (const auto& test : test_cases()) {
        try { test.run(); std::cout << "[PASS] " << test.name << '\n'; }
        catch (const std::exception& e) { ++failed; std::cerr << "[FAIL] " << test.name << ": " << e.what() << '\n'; }
        catch (...) { ++failed; std::cerr << "[FAIL] " << test.name << ": unknown exception\\n"; }
    }
    std::cout << test_cases().size() << " tests, " << failed << " failures\\n";
    return failed == 0 ? 0 : 1;
}
