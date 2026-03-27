#pragma once

#include <chrono>
#include <string>
#include <unordered_map>
#include <iostream>

namespace perf {

struct ProfileResult {
    std::string name;
    long long duration_us;
    size_t call_count;
};

class Profiler {
public:
    static Profiler& Instance() {
        static Profiler instance;
        return instance;
    }
    
    void BeginProfile(const std::string& name) {
        auto& data = profiles_[name];
        data.start = std::chrono::high_resolution_clock::now();
    }
    
    void EndProfile(const std::string& name) {
        auto end = std::chrono::high_resolution_clock::now();
        auto& data = profiles_[name];
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - data.start).count();
        data.total_duration += duration;
        data.call_count++;
    }
    
    void PrintResults() {
        std::cout << "\n=== Performance Profile ===\n";
        for (const auto& [name, data] : profiles_) {
            double avg = data.call_count > 0 ? static_cast<double>(data.total_duration) / data.call_count : 0;
            std::cout << name << ":\n"
                      << "  Calls: " << data.call_count << "\n"
                      << "  Total: " << data.total_duration << " us\n"
                      << "  Avg: " << avg << " us\n";
        }
    }

private:
    struct ProfileData {
        std::chrono::high_resolution_clock::time_point start;
        long long total_duration = 0;
        size_t call_count = 0;
    };
    
    std::unordered_map<std::string, ProfileData> profiles_;
};

class ScopedTimer {
public:
    ScopedTimer(const std::string& name) : name_(name) {
        Profiler::Instance().BeginProfile(name_);
    }
    
    ~ScopedTimer() {
        Profiler::Instance().EndProfile(name_);
    }

private:
    std::string name_;
};

} // namespace perf

#define PROFILE_SCOPE(name) perf::ScopedTimer timer##__LINE__(name)
#define PROFILE_FUNCTION() PROFILE_SCOPE(__FUNCTION__)
