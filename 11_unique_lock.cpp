// Topic: unique_lock in c++ (unique_lock<mutex> lock(m1))
/*
    1--> The class unique_lock is a mutex ownership wrapper.
    2--> It allows
        a.Can have Different Locking Strategies.
        b.Time constrained attempts at locking (try_lock_for, try_lock_until)
        c.recursive locking
        d.transfer of lock ownership (move not copy)
        e.condition variables.
    
    // LOCKING STRATEGIES
    TYPE            EFEECTS
    defer_lock      do not acquire ownership of the mutex.
    try_to_lock     try to acquire ownership of the mutex without blocking.
    adopt_lock      assume the calling thread already has ownership of the mutex
*/
#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>
using namespace std;
using namespace std::chrono;
mutex m;
int buffer=0;
void task(int t,int var)
{
    unique_lock<mutex> lock(m,defer_lock);
    // some instructions to be executed 
    m.lock();
    for(int i=0;i<var;i++)
    {
        buffer+=1;
        cout<<"Thread [---t"<<t<<"---] Enterd the critical section and updated the buffer to -> "<<buffer<<"\n\n";
    }
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(task,1,100);

    auto start_t2=high_resolution_clock::now();
    thread t2(task,2,100);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Duration for which thread t1 executed is ---> "<<duration_t1.count()<<"\n";

    cout<<"Duration for which thread t2 executed is --->"<<duration_t2.count()<<"\n";

    return(0);
}

//adopt_lock();
#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>
using namespace std;
using namespace std::chrono;
mutex m;
int buffer=0;
void task(int t,int var)
{
    //unique_lock<mutex> lock(m);
    //unique_lock<mutex> lock(m,defer_lock);
    m.lock();
    unique_lock<mutex>lock(m,adopt_lock);
    for(int i=0;i<var;i++)
    {
        buffer+=1;
        cout<<"Thread [---t"<<t<<"---] Enterd the critical section and updated the buffer to -> "<<buffer<<"\n\n";
    }
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(task,1,100);

    auto start_t2=high_resolution_clock::now();
    thread t2(task,2,100);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Duration for which thread t1 executed is ---> "<<duration_t1.count()<<"\n";

    cout<<"Duration for which thread t2 executed is --->"<<duration_t2.count()<<"\n";

    return(0);
}

// ownership_transfer using move
#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>
using namespace std;
using namespace std::chrono;
mutex m;
int buffer=0;
void task(int t,int var)
{
    //unique_lock<mutex> lock(m);
    //unique_lock<mutex> lock(m,defer_lock);
    unique_lock<mutex> lock(m);
    unique_lock<mutex> lock1(move(lock));
    for(int i=0;i<var;i++)
    {
        buffer+=1;
        cout<<"Thread [---t"<<t<<"---] Enterd the critical section and updated the buffer to -> "<<buffer<<"\n\n";
    }
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(task,1,100);

    auto start_t2=high_resolution_clock::now();
    thread t2(task,2,100);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Duration for which thread t1 executed is ---> "<<duration_t1.count()<<"\n";

    cout<<"Duration for which thread t2 executed is --->"<<duration_t2.count()<<"\n";

    return(0);
}