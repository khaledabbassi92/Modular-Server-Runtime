#pragma once
#include <functional>
#include <iostream>
#include <string>
#include <vector>
struct TestCase { std::string name; std::function<void()> run; };
std::vector<TestCase>& test_cases();
struct TestRegistrar {
    TestRegistrar(std::string name, std::function<void()> fn) { test_cases().push_back({std::move(name), std::move(fn)}); }
};
#define TEST(name) static void name(); static TestRegistrar reg_##name(#name, name); static void name()
#define REQUIRE(expr) do { if (!(expr)) throw std::runtime_error(std::string("requirement failed: ") + #expr + " at " + __FILE__ + ":" + std::to_string(__LINE__)); } while(false)
