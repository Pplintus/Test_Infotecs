#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <functional>

struct TestStats {
    int passed = 0;
    int failed = 0;
};

inline TestStats& getStats() {
    static TestStats stats;
    return stats;
}

inline void checkCondition(bool condition, const std::string& message,
    const char* file, int line) {
    if (condition) {
        getStats().passed++;
    }
    else {
        getStats().failed++;
        std::cerr << "[FAILED] " << message
            << " (" << file << ":" << line << ")" << std::endl;
    }
}

#define CHECK(condition) \
    checkCondition((condition), #condition, __FILE__, __LINE__)

inline std::vector<std::pair<std::string, std::function<void()>>>& getTestRegistry() {
    static std::vector<std::pair<std::string, std::function<void()>>> registry;
    return registry;
}

struct TestRegistrar {
    TestRegistrar(const std::string& name, std::function<void()> fn) {
        getTestRegistry().emplace_back(name, fn);
    }
};

#define TEST(name) \
    void name(); \
    TestRegistrar registrar_##name(#name, name); \
    void name()

inline int runAllTests() {
    for (auto& [name, fn] : getTestRegistry()) {
        std::cout << "Running: " << name << std::endl;
        fn();
    }
    std::cout << "\n=== Results: " << getStats().passed << " passed, "
        << getStats().failed << " failed ===" << std::endl;
    return getStats().failed == 0 ? 0 : 1;
}