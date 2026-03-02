#include<iostream>
#include<thread>
#include<chrono>
#include<algorithm>
using namespace std;
using namespace std::chrono;
typedef unsigned long long ull;
ull oddSum=0,evenSum=0;
void findEven(ull start,ull end)
{
    for(ull i=start;i<=end;i++)
    evenSum=(!(i&1))?(evenSum+1):(evenSum);
    
}
void findOdd(ull start,ull end)
{
    for(ull i=start;i<=end;i++)
    oddSum=((i&1))?(oddSum+1):(oddSum);
}
int main()
{
    ull start=0,end=1900000000;
    auto start_time=high_resolution_clock::now();
    thread t1(findEven,start,end),t2(findOdd,start,end);
    //findEven(start,end);
    //findOdd(start,end);
     t1.join();
    t2.join();
    auto stop_time=high_resolution_clock::now();
    auto time_duration=duration_cast<seconds>(stop_time-start_time);
    cout<<"OddSum-> "<<oddSum<<"\n";
    cout<<"EvenSum-> "<<evenSum<<"\n";
    cout<<"Time consumed by program -> "<<(time_duration.count())<<"\n";


}