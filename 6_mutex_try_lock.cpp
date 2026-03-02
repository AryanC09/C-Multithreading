/*
    0. try_lock() tries to lock the mutex it returns true on sucessful lock acquisition and return true otherwise it returns false.
    1. if try_lock() is not able to lock the mutex then the thread doesn't get blocked it continues its execution and that;s why it is called non-blocking
    2. if try_lock() is again called by the same thread which owns the mutex , the behaviour is undefined.
        this situation is undefined behaviour 
*/
#include<iostream>
#include<chrono>
#include<thread>
#include<mutex>
using namespace std;
using namespace std::chrono;
typedef long long ll;
mutex m;
ll sum=0;
void func()
{
    for(int i=0;i<1000000;i++)
    {
        if(m.try_lock()) // returns a boolean value if 
            sum+=1;
        m.unlock();
    }    
}
int main()
{

    auto start_t1=high_resolution_clock::now();
    thread t1(func);
    auto start_t2=high_resolution_clock::now();
    thread t2(func);
    
    t1.join();
    auto stop_t1=high_resolution_clock::now();
    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);
    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"duration for thread t1 ran is -> "<<duration_t1.count()<<"\n\n";

    cout<<"duration for which thread t2 ran is -> "<<duration_t2.count()<<"\n\n";

    cout<<"value of sum is as follow -> "<<sum<<"\n\n";

    return(0);

}