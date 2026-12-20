#pragma once
#include "TuringTransition.h"
#include <vector>

struct TuringState
{
	std::vector<TuringTransition> transitions;
};