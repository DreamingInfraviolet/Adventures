#pragma once
#include <vector>
#include <functional>
#include <cassert>
#include "easylogging++.h"
#include "Mutatable.h"
#include "TuringState.h"
#include "Random.h"
#include "TuringRuntimeData.h"
#define MIN_TURING_CHAR 46
#define MAX_TURING_CHAR 57


class TuringMachine : public Mutatable
{
private:
	unsigned mId;
	std::vector<std::string> mTapes;
	std::vector<TuringState> mStates;

	void randomiseState(TuringState& s)
	{
		auto nTransitions = random(1, mStates.size() + 1);
	
		s.transitions.resize(nTransitions);
		for (auto& transition : s.transitions)
		{
			auto movement = random(0, (int)TuringTransition::HeadMovement::COUNT);
			transition.movement = (TuringTransition::HeadMovement) movement;
			transition.target = random(0, mStates.size());
			transition.oldChar = random(MIN_TURING_CHAR, MAX_TURING_CHAR + 1);
			transition.newChar = random(MIN_TURING_CHAR, MAX_TURING_CHAR + 1);
			transition.affectedSrcTape = random(0, mTapes.size());
			transition.affectedDstTape = random(0, mTapes.size());
		}
	}

	void createRandomStates(unsigned n)
	{
		mStates.resize(n);
		for (auto& state : mStates)
		{
			randomiseState(state);
		}
	}

	void mutateState(TuringState& state)
	{
		auto& randomTransition = state.transitions[random(0, state.transitions.size())];

		auto possibleActions = std::vector<std::function<void()>>{
			[&]() {
				int newMovement = random(0, (int)TuringTransition::HeadMovement::COUNT);
				LOG(INFO) << "Mutating head movement "
					<< (int) randomTransition.movement << " -> " << (int) newMovement;
				randomTransition.movement = (TuringTransition::HeadMovement) newMovement;
			},
			[&]() {
				LOG(INFO)
					<< "Mutating transition "
					<< randomTransition.target
					<< " -> "
					<< (randomTransition.target = random(0, mStates.size()));
				
			},
			[&]() {
				LOG(INFO)
					<< "Mutating old char"
					<< randomTransition.oldChar
					<< " -> "
					<< (randomTransition.oldChar = random(MIN_TURING_CHAR, MAX_TURING_CHAR + 1));
			},
			[&]() {
				LOG(INFO)
					<< "Mutating new char"
					<< randomTransition.newChar
					<< " -> "
					<< (randomTransition.newChar = random(MIN_TURING_CHAR, MAX_TURING_CHAR + 1));
			},
				[&]() {
				LOG(INFO)
					<< "Mutating affected src tape "
					<< randomTransition.affectedSrcTape
					<< " -> "
					<< (randomTransition.affectedSrcTape = random(0, this->tapes().size()));
			},
			[&]() {
				LOG(INFO)
					<< "Mutating affected dst tape "
					<< randomTransition.affectedDstTape
					<< " -> "
					<< (randomTransition.affectedDstTape = random(0, this->tapes().size()));
			}
		};
		
		// Perform random mutation
		possibleActions[random(0, possibleActions.size())]();
	}

public:

	TuringMachine(const std::initializer_list<unsigned>& tapeSizes, unsigned nStates)
	{
		static unsigned sId = 0;
		mId = sId++;

		for (auto size : tapeSizes)
		{
			auto str = std::string();
			str.resize(size);
			mTapes.push_back(std::move(str));
		}

		createRandomStates(nStates);
		resetTapes();
	}

	decltype(mTapes)& tapes()
	{
		return mTapes;
	}

	void mutate(double chance, bool mutateAtLeastOnce = true) override
	{
		LOG(INFO) << "Mutating TM " << mId;
		bool mutated = false;

		// One mutation may involve adding a state.
		// Probability of this should be same as mutating a state.
		if (random(0.0, 1.0) < chance / 10.0)
		{
			mStates.emplace_back();
			randomiseState(mStates.back());
		}

		// Or... erase random element.
		if (mStates.size() > 1 && random(0.0, 1.0) < chance / 10.0)
		{
			mStates.erase(mStates.begin() + random(0, mStates.size()));

			for (auto& state : mStates)
			{
				for (auto& transition : state.transitions)
				{
					transition.target %= mStates.size();
				}
			}
		}

		// Try to mutate by chance
		for (auto& state : mStates)
		{
			if (random(0.0, 1.0) < chance)
			{
				mutateState(state);
				mutated = true;
			}
		}

		if (mutateAtLeastOnce && !mutated)
		{
			// Pick random state to mutate
			int target = random(0, mStates.size());
			mutateState(mStates[target]);
		}
	}
		
	void runForNSteps(unsigned nsteps)
	{
		LOG(INFO) << "Running TM " << mId << "for " << nsteps << " steps.";

		TuringRuntimeData runtime(mTapes.size(), mStates[0]);
			
		// Perform n steps
		for (unsigned step = 0; step < nsteps; ++step)
		{
			// Find suitable transition
			auto state = runtime.currentState;
			bool transitionFound = false;

			for (auto& transition : state->transitions)
			{
				auto& srctape = mTapes[transition.affectedSrcTape];
				auto& srchead = runtime.heads[transition.affectedSrcTape];
				char c = srctape[srchead];

				// If found, execute
				if (c == transition.oldChar)
				{
					auto& dsttape = mTapes[transition.affectedDstTape];
					auto& dsthead = runtime.heads[transition.affectedDstTape];

					// Replace char
					dsttape[dsthead] = transition.newChar;

					// Move head
					switch (transition.movement)
					{
					case TuringTransition::HeadMovement::Left:
						if (srchead != 0) --srchead;
						break;
					case TuringTransition::HeadMovement::Right:
						if (srchead != srctape.size() - 1) ++srchead;
						break;
					default:
						assert(transition.movement == TuringTransition::HeadMovement::Stay);
					}

					// Update state
					runtime.currentState = &mStates[transition.target];

					transitionFound = true;

					// Break out of transition search
					break;
				} // End of successful transition block
			} // End of transition search

		} // End of steps loop
	}

	void resetTapes()
	{
		for (auto& tape : mTapes)
		{
			memset((void*) tape.c_str(), MIN_TURING_CHAR, tape.size());
		}
	}
}; 	
