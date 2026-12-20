#pragma once
#include <vector>
#include "TuringState.h"

struct TuringRuntimeData
{
	TuringState* currentState;
	std::vector<unsigned> heads;

	TuringRuntimeData(unsigned nTapes, TuringState& state)
	{
		heads.resize(nTapes);
		currentState = &state;
	}
};