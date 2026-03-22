#pragma once

#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace hs::tests {

class TestFailure : public std::runtime_error {
  public:
    explicit TestFailure(const std::string& message) : std::runtime_error(message) {}
};

using TestFunction = std::function<void()>;

struct TestCase {
    std::string name;
    TestFunction function;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

class Registrar {
  public:
    Registrar(std::string name, TestFunction function) {
        registry().push_back({std::move(name), std::move(function)});
    }
};

template <typename Left, typename Right>
void assert_equal(const Left& left, const Right& right, std::string_view left_expr, std::string_view right_expr, const char* file, int line) {
    if (!(left == right)) {
        std::ostringstream message;
        message << file << ':' << line << " assertion failed: expected " << left_expr << " == " << right_expr;
        throw TestFailure(message.str());
    }
}

inline void assert_true(bool condition, std::string_view expression, const char* file, int line) {
    if (!condition) {
        std::ostringstream message;
        message << file << ':' << line << " assertion failed: " << expression;
        throw TestFailure(message.str());
    }
}

inline int run_all() {
    int failures = 0;

    for (const auto& test : registry()) {
        try {
            test.function();
            std::cout << "[PASS] " << test.name << '\n';
        } catch (const std::exception& exception) {
            ++failures;
            std::cerr << "[FAIL] " << test.name << ": " << exception.what() << '\n';
        } catch (...) {
            ++failures;
            std::cerr << "[FAIL] " << test.name << ": unknown exception\n";
        }
    }

    return failures;
}

}  // namespace hs::tests

#define HS_TEST(name)                                      \
    void name();                                           \
    namespace {                                            \
    const ::hs::tests::Registrar registrar_##name(#name, &name); \
    }                                                      \
    void name()

#define HS_ASSERT(expression) \
    ::hs::tests::assert_true((expression), #expression, __FILE__, __LINE__)

#define HS_ASSERT_EQ(left, right) \
    ::hs::tests::assert_equal((left), (right), #left, #right, __FILE__, __LINE__)
