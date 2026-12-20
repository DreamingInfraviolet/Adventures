#pragma once
#include <random>

static std::mt19937 gRandomGen(time(0));

long long random(long long min, long long max)
{
	std::uniform_int_distribution<long long> dist(min, max - 1);
	return dist(gRandomGen);
}

int random(int min, int max)
{
	return (int) random((long long)min, (long long)max);
}

double random(double min, double max)
{
	std::uniform_real_distribution<double> dist(min, max);
	return dist(gRandomGen);
}