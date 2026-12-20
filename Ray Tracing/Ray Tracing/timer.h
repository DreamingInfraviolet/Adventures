#include <chrono>
#define START_TIMER auto sc1_=std::chrono::steady_clock::now();
#define END_TIMER auto sc2_ = std::chrono::steady_clock::now(); auto timeSpan = std::chrono::duration_cast<std::chrono::milliseconds> (sc2_-sc1_);  std::cout << timeSpan.count()<<"\n";
// Does not print, but creates - float duration;
#define END_TIMER_DURATION auto sc2_ = std::chrono::steady_clock::now(); auto timeSpan = std::chrono::duration_cast<std::chrono::milliseconds> (sc2_-sc1_);  auto duration = timeSpan.count();