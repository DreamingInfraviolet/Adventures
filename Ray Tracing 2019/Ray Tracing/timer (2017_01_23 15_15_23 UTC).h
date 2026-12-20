#include <chrono>
#define START_TIMER std::chrono::steady_clock::time_point sc1_=std::chrono::steady_clock::now();
#define END_TIMER std::chrono::steady_clock::time_point sc2_ = std::chrono::steady_clock::now(); std::chrono::duration<double> timeSpan = std::chrono::duration_cast<std::chrono::duration<double> > (sc2_-sc1_);  std::cout << timeSpan.count()<<"\n";
// Does not print, but creates - float duration;
#define END_TIMER_DURATION std::chrono::steady_clock::time_point sc2_ = std::chrono::steady_clock::now(); std::chrono::duration<double> timeSpan = std::chrono::duration_cast<std::chrono::duration<double> > (sc2_-sc1_);  float duration = timeSpan.count();