#pragma once
#define NPOS ((unsigned)std::string::npos)
#include <string>
std::string ToString(int num);
void Error(const char error[], unsigned line = NPOS);
void Warning(const char error[], unsigned line = NPOS);