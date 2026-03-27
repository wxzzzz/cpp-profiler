#include "profiler.h"
#include <vector>
#include <algorithm>
#include <thread>

void HeavyComputation() {
    PROFILE_FUNCTION();
    
    std::vector<int> data(1000000);
    for (int i = 0; i < 1000000; ++i) {
        data[i] = i * i;
    }
    std::sort(data.begin(), data.end());
}

void LightWork() {
    PROFILE_FUNCTION();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
}

int main() {
    {
        PROFILE_SCOPE("Main Loop");
        
        for (int i = 0; i < 5; ++i) {
            HeavyComputation();
        }
        
        for (int i = 0; i < 10; ++i) {
            LightWork();
        }
    }
    
    perf::Profiler::Instance().PrintResults();
    return 0;
}
