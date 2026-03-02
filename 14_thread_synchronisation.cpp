/*
    THREAD SYNCHRONISATION

    POINTS:
    A--> THREAD OR PROCESS SYNCHRONIZE TO ACCESS THE CRITICAL SECTION
    B--> CRITICAL SECTION IS ONE OR COLLECTION OF PROGRAM STATEMENTS WHICH SHOULD BE EXECUTED BY ONLY ON THREAD OR PROCESS AT A TIME;
*/
#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>
using namespace std;
using namespace std::chrono;
typedef long long ll;
ll critical_section=0;
mutex m;
void task(ll var)
{
    for(ll i=0;i<var;i++)
    {
        m.lock();
        critical_section+=1;
        m.unlock();
    }
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(task,10000000);

    auto start_t2=high_resolution_clock::now();
    thread t2(task,10000000);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    cout<<"Value of the Critical Section after running of both the threads ---> "<<critical_section<<"\n";

    return(0);
}
