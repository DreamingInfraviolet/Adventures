#include <iostream>
#include <string>

using namespace std;

struct WeirdError {
public: int size;
WeirdError (int i) {size = i;}};

void test (std::string& test)
{
if (test.length() > 5) throw WeirdError(test.length());
cout << test;

}



int main ()
{

try {
std::string test1 = "yooooo0";
test (test1);
}
catch (WeirdError x)
{
std::cout << x.size;
}
}