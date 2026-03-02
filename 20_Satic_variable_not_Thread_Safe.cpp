#include<iostream>

#include<thread>

#include<mutex>

#include<chrono>

using namespace std;

using namespace std::chrono;

mutex m;

static int s=0;

void func(int count)
{
    m.lock();
    while(count--)
    s+=1;
    m.unlock();
}

int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(func,100000);

    auto start_t2=high_resolution_clock::now();
    thread t2(func,100000);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(start_t2-start_t1);

    cout<<"The time for which the thread t1 runs--> "<<duration_t1.count()<<"\n";

    cout<<"The time for which the thread t2 runs--> "<<duration_t2.count()<<"\n"; 

    cout<<"The value of the static variable is --> "<<s<<"\n";
    
    return(0);
}