#include <iostream>
#include <thread>
#include <vector>
#include <time.h>
#include <math.h>
#include <fstream>

#define BEGIN_BENCHMARK clock_t startTime = clock();
#define END_BENCHMARK {cout << double( clock() - startTime ) / (double)CLOCKS_PER_SEC<< " seconds." << endl;}

using namespace std;

typedef unsigned long integer;

inline bool isPrime (integer& number)
{
unsigned max = sqrt(number)+1;
for (integer i = 2; i < max; i++)
if (number % i == 0) return false;

return true;
}

void searchThread (vector<integer>* list, integer start, integer end)
{
end++; //to avoid <= 78498

for (integer i = start; i < end; i++)
{
if (isPrime(i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);

if (isPrime(++i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);
if (isPrime(++i)) list->push_back (i);
}

}

vector <integer> search (integer max)
{
vector <integer> vec1, vec2, vec3, vec4, vecFinal;
vecFinal.push_back (3); vecFinal.push_back(5);
vecFinal.push_back(7);

thread t1 (searchThread, &vec1, 10, (integer)max*0.25);
thread t2 (searchThread, &vec2, (integer)max*0.25+1, (integer)max*0.5);
thread t3 (searchThread, &vec3, (integer)max*0.5+1, (integer)max*0.75);
thread t4 (searchThread, &vec4, (integer)max*0.75+1, max);

t1.join();
t2.join();
t3.join();
t4.join();

vecFinal.insert (vecFinal.end(), vec1.begin(), vec1.end());
vecFinal.insert (vecFinal.end(), vec2.begin(), vec2.end());
vecFinal.insert (vecFinal.end(), vec3.begin(), vec3.end());
vecFinal.insert (vecFinal.end(), vec4.begin(), vec4.end());

return vecFinal;
}

int main ()
{
unsigned int max = ~0;
BEGIN_BENCHMARK
vector<integer> primeNumbers = search (100000);
END_BENCHMARK
ofstream primeNumbersFile ("Prime Numbers.txt");
//for (unsigned i = 0; i+3< primeNumbers.size(); i+=4)
//cout << primeNumbers[i] << "      "<<primeNumbers[i+1]<<"      "<<primeNumbers[i+2]<<"      "<<primeNumbers[i+3]<<'\n';
cout << primeNumbers.size();

primeNumbersFile.close();
cout << "\nDone :3";



}