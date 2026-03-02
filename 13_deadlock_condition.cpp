#include<iostream>
#include<chrono>
#include<mutex>
#include<thread>
using namespace std;
using namespace std::chrono;
mutex m1,m2;

void thread1()
{
    m1.lock();
    this_thread::sleep_for(seconds(1));
    m2.lock();
    cout<<"thread t1 executed\n";
    m1.unlock();
    m2.unlock();
}

void thread2()
{
    m2.lock();
    this_thread::sleep_for(seconds(1));
    m1.lock();
    cout<<"Thread t2 executed\n";
    m2.unlock();
    m1.unlock();
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(thread1);

    auto start_t2=high_resolution_clock::now();
    thread t2(thread2);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"The time taken  by the thread t1 for execution --> "<<duration_t1.count()<<"\n";
    
    cout<<"The time taken by the thread t2 for execution ---> "<<duration_t2.count()<<"\n";

    return(0);
}