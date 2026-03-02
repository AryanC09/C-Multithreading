/*
    1--> It is same as mutex but same thread can lock one mutex multiple times using recursive _mutex
    2--> if thread t1 first all lock/try_lock on recursive mutex m1, then m1 is locked by T1 , now as T1 is running in recursion T1 can call lock/try lock any number of times there is no issue
        But if T1 have acquired 1o times lock/try_lock in mutex m  then thread t1 will have to unlock  it 10 times otherwise no other thread will be able to lock mutex m
        It means recursive_mutex keeps count how many times it was locked so that many times it should be unlocked .
        
    3--> How many times we can lock recursive_mutex is not defined but when that number reaches and if we aare callin lock() it will return 
        std::system_error OR if we were calling try_lock() then it will return false.
*/
#include<iostream>
#include<thread>
#include<chrono>
#include<mutex>
using namespace std;
using namespace std::chrono;

recursive_mutex m;
int buffer = 0;
void recursion(char c, int var)
{
    if(var<0)
    return;
    m.lock();
    cout<<"Thread t"<<c<<" Entered and updated buffer"<<buffer++<<"\n";
    recursion(c,--var);
    m.unlock();
    cout<<"Thread t"<<c<<" Released the lock "<<"\n\n";
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(recursion,'1',10);

    auto start_t2=high_resolution_clock::now();
    thread t2(recursion,'2',10);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();
    

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Time for which thread t1 executed ---> "<<duration_t1.count()<<"\n";

    cout<<"Time for which thread t2 executed ---> "<<duration_t2.count()<<"\n";

}