// Example program
#include <iostream>
#include <string>
#include <bitset>
#include <algorithm>
#include <vector>
#include <iomanip>
#include <cassert>
#include <memory>

// b ^= ((a[i / 32] >> (i % 32)) & (a[j / 32 + size / 32] >> (j % 32)) & 1 ) << ((i + j) % 32);

// Problem statement:
// 	b = g(a)

// 	find g`, such that g`(b) = a

// Can not simply loop, as its content depends on variables

// for (int i = 0; i < size; i++)
//     for (int j = 0; j < size; j++)
//     	...

// But we can reverse it (checked):

// for (int i = size - 1; i >= 0; i--)
//     for (int j = size - 1; j >= 0; j--)
//         ...

// ?0 = 0
// ?1 ^= q(a, 1)
// ?2 ^= q(a, 2)
// ?3 ^= q(a, 3)
// b ^= q(a, 4)

// Doesnt matter that the input is a sequence of numbers, as this can be emulated using a more complicated q operation with one huge number

// Notes:
// 	* Multiple numbers we are working with can be concatenated into 1 number
// 	* Indexing can be effected using & flag (anything ^ 0 = anything, while anything & 0 = 0)
// 	* Loop indices can be pre-generated, with index being one number, compensated by bit trickery

// Therefore encryption can be fully simplified to:
// 	for i in indices:
// 		b = b ^ q(a, i)

// z = q(a, i)
// find q_ such that
// a = q_(z, i)

// Hint:
// "If there are several possible decoded values, you should display all the possibilities in alphabetical order."

// So: Exact solution difficult or impossible!

// Hint:
// Encoding function incredibly convoluted. We dont care about reversing it.


// // Break up into parts:

// r = ((a[i / 32] >> (i % 32)) & (a[j / 32 + size / 32] >> (j % 32)) & 1 )
// s = ((i + j) % 32)
// b ^= r << s;

// r = ( 0 | 1 )

// b ^= (0 | 1) << ((i + j) % 32)

// // So the entire thing... Flips a bit based on 'a'.
// // But, we know which bit it flips.

// // If bit flips, r = 1
// ((a[i / 32] >> (i % 32)) & (a[j / 32 + size / 32] >> (j % 32)) & 1 )

// // If bit flips, r is even
// (a[i / 32] >> (i % 32)) & (a[j / 32 + size / 32] >> (j % 32))

// // range: a[0, size/2] >> [0, 31]
// a[i / 32] >> (i % 32)

// // range: a[size/2, size] >> [0, 31]
// a[j / 32 + size / 32] >> (j % 32)

// // Let me guess... Bit will only flip if (i % 32) > size / 2 &  

// for (int i = 0; i < size; i++)
// {
//     for (int j = 0; j < size; j++)
//     {
//     	b[(i + j) / 32] <- b ^ f(a, b)
//   	}
// }


// Every hex bit affected by every 'a' bit :/
// But, every hex bit affected only by 32 iterations (assuming size=32)

using namespace std;

class TernaryUnsigned
{
	unsigned assignments = 0;
	unsigned unknowns = ~0;

public:

	enum BitState { Zero = 0, One = 1, Unknown = 2 };

	BitState retrieve(unsigned bit) const
	{
		unsigned shift = 31 - bit;
		if (unknowns & (1 << shift))
			return Unknown;
		else
			return BitState((assignments & (1 << shift)) >> shift);
	}

	bool assignedFully()
	{
		return unknowns == 0;
	}

	void assign(unsigned bit, bool value)
	{
		unsigned shift = 31 - bit;
		assignments &= ~(1 << shift);
		assignments |= static_cast<unsigned>(value) << shift;
		unknowns &= ~(1 << shift);
	}

	unsigned getRaw() const
	{
		return assignments;
	}
};

struct Location
{
	int index = 0;
	int bit = 0;

	Location(int index, int bit)
		: index(index), bit(bit) {}

	bool operator < (const Location& l) const
	{
		if (index < l.index)
		{
			return true;
		}
		else if (index == l.index)
		{
			return bit < l.bit;
		}
		else return false;
	}

	bool access(const unsigned* a) const
	{
		return (bool)((a[index] >> (31 - bit)) & 1);
	}

	TernaryUnsigned::BitState access(const TernaryUnsigned* a) const
	{
		return a[index].retrieve(bit);
	}

	void assign(unsigned* a, bool value) const
	{
		unsigned shift = 31 - bit;
		a[index] &= ~(1 << shift);
		a[index] |= (static_cast<unsigned>(value) << shift);
	}

	void assign(TernaryUnsigned* a, bool value) const
	{
		a[index].assign(bit, value);
	}
};

unsigned ComputeFlag(int size, unsigned* a, int i, int j)
{
	return ((a[i / 32] >> (i % 32)) &
		(a[j / 32 + size / 32] >> (j % 32)) & 1) << ((i + j) % 32);
}

unsigned TwoOnes[] = { 0xffffffff, 0xffffffff };

/** Returns (for b[bIndex][bBitIndex]), all pairs of (q & r) from 'a' that affect that bit */
vector<pair<Location,Location>> PossibleABitsAffectingB(int size, unsigned bIndex, unsigned bBitIndex)
{
	vector<pair<Location, Location>> output;

	// The idea is that b[x][y] is only affected on very few iterations featuring known values of a.
	// If a bit in b is flipped, it was either not touched, or flipped twice.
	// Each bit of b can only be affected by up to 4 locations in a.

	for (int i = 0; i < size; i++)
		for (int j = 0; j < size; j++) {

			unsigned index = (i + j) / 32;
			unsigned lshift = (i + j) % 32;

			// If this does not affect the bit we are investigating
			if (index != bIndex || 31 - lshift != bBitIndex)
			{
				continue;
			}

			// We are interested in this bit.

			// Find indices of 'a' drawn on by hashing algorithm
			int aIndex0 = i / 32;
			int aIndex1 = j / 32 + size / 32;
			int aBitIndex0 = 31 - (i % 32);
			int aBitIndex1 = 31 - (j % 32);

			Location l0(aIndex0, aBitIndex0), l1(aIndex1, aBitIndex1);

			output.push_back(make_pair(l0, l1));
		}
	return output;
}

void AlienFunction(int size, unsigned* a, unsigned* b)
{
	for (int i = 0; i < size / 16; i++) {   // Write size / 16 zeros to b
		b[i] = 0;
	}

	// b(i+j) creates a sliding window effect.
	// b(0:32), b(1:33), b(2:34)... etc.


	for (int i = 0; i < size; i++)
		for (int j = 0; j < size; j++) {
			unsigned flag = ComputeFlag(size, a, i, j);
			b[(i + j) / 32] ^= flag;

			//std::cout << "\ni = " << i << ", j = " << j << ", flag = " << flag << "\n";
			//std::cout << "Flipping b[" << ((i + j) / 32) << "][" << (31 - ((i + j) % 32)) << "]" << "\n";
			//std::cout << "Flipping if a[" << (i/32) << "][" << (31 - (i % 32)) << "a[" << (j / 32 + size / 32) << "][" << (31 - (j % 32)) << "\n";

			for (int z = 0; z < size / 16; ++z)
			{
				//std::cout << std::bitset<32>(b[z]) << " ";
			}
		}

	for (int z = 0; z < size / 16; ++z)
	{
		std::cout << "\n" << hex << (b[z]) << " ";
	}
}

bool VerifyBelief(vector<TernaryUnsigned>& newBelief0,
				 const unsigned* b,
				 const vector<pair<Location, vector<pair<Location, Location>>>>& sortedAssignmentSequences)
{
	for (auto& assignment : sortedAssignmentSequences)
	{
		auto& sequence = assignment.second;
		auto& bIndex = assignment.first;

		if (sequence.size() == 0)
			continue;

		vector<bool> conjunctions;
		conjunctions.reserve(sequence.size());

		bool shouldSkipDueToUnknowns = false;

		for (auto conjunction : sequence)
		{
			auto bit0 = conjunction.first.access(&newBelief0[0]);
			auto bit1 = conjunction.second.access(&newBelief0[0]);

			if (bit0 == TernaryUnsigned::Unknown | bit1 == TernaryUnsigned::Unknown)
			{
				shouldSkipDueToUnknowns = true;
				break;
			}

			conjunctions.emplace_back((bool) (bit0 & bit1));
		}

		if (shouldSkipDueToUnknowns)
		{
			continue;
		}

		bool result = false;
		for (auto& conjunction : conjunctions)
		{
			result ^= conjunction;
		}

		const bool expected = bIndex.access(b);

		return result == expected;
	}

	return true;
}

// Pushes all answers into allAnswers
void SolveRecurse(vector<TernaryUnsigned>& belief, vector<vector<unsigned>> allAnswers,
				 const unsigned* b, unsigned startSequence,
			     const vector<pair<Location, vector<pair<Location, Location>>>>& sortedAssignmentSequences)
{
	// Loop through sequences
	for (int i = startSequence; i < sortedAssignmentSequences.size(); ++i)
	{
		// Helper variables
		auto& element = sortedAssignmentSequences[i];
		auto& bIndex = element.first;
		auto& sequence = element.second;
		auto* beliefptr = &belief[0];

		// If all assigned, push as solution and continue
		{
			bool assignedFully = true;
			for (auto& subbelief : belief)
			{
				if (!subbelief.assignedFully())
				{
					assignedFully = false;
					break;
				}
			}

			if (assignedFully)
			{
				vector<unsigned> answer;
				answer.resize(belief.size());

				for (int j = 0; j < belief.size(); ++j)
				{
					answer[j] = belief[j].getRaw();
				}

				allAnswers.push_back(answer);
				cout << "Found answer\n";
				return;
			}
		}

		// If the sequence is empty, it has no use.
		if (sequence.size() == 0)
		{
			assert(bIndex.access(b) == false);
			continue;
		}
		else
		{
			// Search for assignments
			bool everythingAssigned = true;
			for (auto& location : sequence)
			{
				auto bit0 = location.first.access(beliefptr);
				auto bit1 = location.first.access(beliefptr);

				if (bit0 != TernaryUnsigned::Unknown && bit1 != TernaryUnsigned::Unknown)
				{
					// Both bits already assigned. Moving on. Increment start location to save time for recursive iterations.
					if (everythingAssigned)
						++startSequence;
					continue;
				}
				else
				{
					everythingAssigned = false;
				}

				// Try new assignments
				
				if (bit0 == TernaryUnsigned::Unknown)
				{
					// bit0 is unassigned
					auto newBelief0 = belief;
					auto newBelief1 = belief;

					location.first.assign(&newBelief0[0], false);
					location.first.assign(&newBelief1[0], true);

					if (VerifyBelief(newBelief0, b, sortedAssignmentSequences))
					{
						SolveRecurse(newBelief0, allAnswers, b, startSequence, sortedAssignmentSequences);
					}
					if (VerifyBelief(newBelief1, b, sortedAssignmentSequences))
					{
						SolveRecurse(newBelief1, allAnswers, b, startSequence, sortedAssignmentSequences);
					}
				}
				if (bit1 == TernaryUnsigned::Unknown)
				{
					// bit1 is unassigned
					auto newBelief0 = belief;
					auto newBelief1 = belief;

					location.second.assign(&newBelief0[0], false);
					location.second.assign(&newBelief1[0], true);

					if (VerifyBelief(newBelief0, b, sortedAssignmentSequences))
					{
						SolveRecurse(newBelief0, allAnswers, b, startSequence, sortedAssignmentSequences);
					}
					if (VerifyBelief(newBelief1, b, sortedAssignmentSequences))
					{
						SolveRecurse(newBelief1, allAnswers, b, startSequence, sortedAssignmentSequences);
					}
				}
					
			}
		}
	}
}

vector<vector<unsigned>> Solve(int size, const unsigned* b, const vector<pair<Location, vector<pair<Location, Location>>>>& sortedAssignmentSequences)
{
	vector<TernaryUnsigned> belief(size / 16);
	vector<vector<unsigned>> allAnswers;
	
	SolveRecurse(belief, allAnswers, b, 0, sortedAssignmentSequences);

	return allAnswers;
}

int main()
{
	// Each bit is a xor-combination of bits from A. Get these combinations.
	vector<pair<Location, vector<pair<Location, Location>>>> assignmentSequence;

	for (int iIndex = 0; iIndex < 2; ++iIndex)
	{
		for (int iBit = 0; iBit < 32; ++iBit)
		{
			//cout << "b[" << iIndex << "][" << iBit << "] ~ ";
			auto locations = PossibleABitsAffectingB(32, iIndex, iBit);
			assignmentSequence.push_back(make_pair(Location(iIndex, iBit), locations));
		}
	}

	// Sort combinations by number of bits from 'a' that went into the bit in 'b'
	sort(assignmentSequence.begin(), assignmentSequence.end(), [](const decltype(assignmentSequence[0])& a,
																  const decltype(assignmentSequence[0])& b)
																  { return a.second.size() < b.second.size(); });

	// Sort each sequence for readability
	for (auto& it : assignmentSequence)
		sort(it.second.begin(), it.second.end());

	// Let's verify that this is correct!
	// PASSED
	/*
	{
		unsigned a[] = { 0xb0c152f9, 0xebf2831f };
		unsigned b[] = { 0x46508fb7, 0x6677e201 };

		for (auto& it : AlocationsForBBits)
		{
			auto expected = it.first.access(b);
			auto sequence = it.second;

			unsigned tmp = 0;

			for (int i = 0; i < sequence.size(); ++i)
			{
				tmp ^= sequence[i].first.access(a) & sequence[i].second.access(a);
			}

			assert(tmp == expected);
		}
	}
	*/

	/*
	auto solutions = Solve(32, new unsigned[2]{ 0x46508fb7, 0x6677e201 }, assignmentSequence);

	cout << "Found " << solutions.size() << " solutions:\n";
	for (auto& solution : solutions)
	{
		for (auto& n : solution)
		{
			cout << n << " ";
		}
		cout << endl;
	}
	*/

	
	// Print out simplified sequence
	for (auto& it : assignmentSequence)
	{
		auto sequence = it.second;
		cout << setw(8) << left << (string("b[") + to_string(it.first.index) + "][" + to_string(it.first.bit) + "]") << " = ";

		for (int i = 0; i < sequence.size(); ++i)
		{
			cout << "( a[" << sequence[i].first.index << "][" << sequence[i].first.bit << "] & "
				<< "a[" << sequence[i].second.index << "][" << sequence[i].second.bit << "] )"
				<< (i == sequence.size() - 1 ? "" : " ^ ");
		}
		cout << "\n";
	}
	
	
	//AlienFunction(32, new unsigned[2]{ 0xffffffff , 0xffffffff }, new unsigned[2]);
	//AlienFunction(32, new unsigned[2]{ 0xb0c152f9 , 0xebf2831f }, new unsigned[2]);
	cin.get();
}
