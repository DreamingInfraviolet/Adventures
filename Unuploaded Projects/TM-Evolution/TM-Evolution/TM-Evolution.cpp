// TM-Evolution.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "easylogging++.h"
INITIALIZE_EASYLOGGINGPP

#include "TuringMachine.h"

int main()
{


	LOG(WARNING) << "Creating machines...";
	std::vector<TuringMachine> machines;
	for (int i = 0; i < 100; ++i)
	{
		machines.push_back(TuringMachine({ 100, 100, 100 }, 50));
	}

	for (int i = 0;; ++i)
	{
		std::vector<std::tuple<TuringMachine*, int, int, int>> result;

		for (auto& machine : machines)
		{
			int a = random(1, 500);
			int b = random(1, 500);
			int expected = a + b;

			auto astr = std::to_string(a);
			auto bstr = std::to_string(b);


			// Write numbers to tape
			memcpy((void*)machine.tapes()[0].c_str(), astr.c_str(), astr.size());
			machine.tapes()[0][astr.size()] = '/';
			memcpy((void*)(machine.tapes()[0].c_str() + astr.size() + 1), bstr.c_str(), bstr.size());

			// Simulate
			machine.runForNSteps(200);

			// Check output for a + b
			std::string actual;
			auto outtape = machine.tapes()[1];
			int fi = 0;
			for (auto c : outtape)
			{
				if (fi++ > 5)
					break;
				if (c > 47 && c < 58)
					actual.push_back(c);
				else break;
			}

			long long actualn = strtoll(actual.c_str(), nullptr, 10);

			int score;
			if (actualn == a || actualn == b)
				score = -1000;
			else
				score = -abs(actualn - expected);

			result.emplace_back(&machine, score, expected, actualn);
		}

		// Sort by fitness
		std::sort(result.begin(), result.end(),
			[](const decltype(result[0])& a, const decltype(result[0])& b) {
			return std::get<1>(a) >  std::get<1>(b);
		});

		LOG_IF(i % 1000 == 0, WARNING) << "generation " << i << ": " << "Top score: " << std::get<1>(result[0]);
		LOG_IF(i % 1000 == 0, WARNING) << "e=" << std::get<2>(result[0]) << ", a="
			<< std::get<3>(result[0]) << " : " << std::get<0>(result[0])->tapes()[1];

		// Keep top n and replicate
		result.resize(10);
		decltype(machines) newContenders;
		for (unsigned j = 0; j < machines.size() / 2; ++j)
		{
			newContenders.push_back(*std::get<0>(result[j % result.size()]));
		}

		// Fill other half with pure random
		for (unsigned j = machines.size() / 2; j < machines.size(); ++j)
		{
			newContenders.push_back(TuringMachine({ 100, 100, 100 }, 10));
		}

		machines.swap(newContenders);

		// Mutate
		for (auto it = machines.begin() + 1; it != machines.end(); ++it)
		{
			it->mutate(0.2);
		}

		for (auto& machine : machines)
		{
			machine.resetTapes();
		}
	}

	LOG(WARNING) << "Done!";
	while (true) {}
	return 0;
}



/*

// TM-Evolution.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "easylogging++.h"
INITIALIZE_EASYLOGGINGPP

#include "TuringMachine.h"

int main()
{


LOG(WARNING) << "Creating machines...";
std::vector<TuringMachine> machines;
for (int i = 0; i < 100; ++i)
{
machines.push_back(TuringMachine({ 100, 100, 100 }, 10));
}

for (int i = 0;; ++i)
{
std::vector<std::pair<TuringMachine*, unsigned>> result;

for (auto& machine : machines)
{
// Fill input tape
machine.tapes()[0][0] = 'h';
machine.tapes()[0][1] = 'e';
machine.tapes()[0][2] = 'l';
machine.tapes()[0][3] = 'l';
machine.tapes()[0][4] = 'o';

// Simulate
machine.runForNSteps(200);

// Check output for repeating "hello"
int score = 0;
auto outtape = machine.tapes()[1];
std::string str = "hello";

// Loop until 'hello' is not repeated on tape.
for (unsigned j = 0; j < outtape.size(); ++j, ++score)
{
if (outtape[j] != str[j % str.size()])
break;
}

result.emplace_back(&machine, score);
}

// Sort by fitness
std::sort(result.begin(), result.end(),
[](const decltype(result[0])& a, const decltype(result[0])& b) {
return a.second > b.second;
});

LOG_IF(i % 1000 == 0, WARNING) << "generation " << i << ": " << "Top 5 scores: " << result[0].second << ", " << result[1].second << ", "
<< result[2].second << ", " << result[3].second << ", " << result[4].second;
LOG_IF(i % 1000 == 0, WARNING) << result[0].first->tapes()[1];

// Keep top n and replicate
result.resize(10);
decltype(machines) newContenders;
for (unsigned j = 0; j < machines.size() / 2; ++j)
{
newContenders.push_back(*result[j % result.size()].first);
}

// Fill other half with pure random
for (unsigned j = machines.size() / 2; j < machines.size(); ++j)
{
newContenders.push_back(TuringMachine({ 100, 100, 100 }, 10));
}

machines = newContenders;

// Mutate
for (auto it = machines.begin() + 1; it != machines.end(); ++it)
{
it->mutate(0.2);
}

for (auto& machine : machines)
{
machine.resetTapes();
}
}

LOG(WARNING) << "Done!";
while (true) {}
return 0;
}



*/