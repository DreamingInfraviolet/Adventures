#include <iostream>
#include <thread>

using namespace std;

void type () {while (true) cout << "1\n";}
void type2() {while(true) cout << "2\n";}
void type3 () {while (true) cout << "3\n";}
void type4() {while(true) cout << "4\n";}
int main ()
{
thread t2 (type2); thread t3(type3); thread t4(type4);
thread t1 (type); t1.join();t2.join();t3.join();t4.join();

}