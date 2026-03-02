/*
    TOPIC: std_lock() in C++ 11
    
    A--> IT IS USED TO LOCK MULTIPLE MUTEX AT THE SAME TIME.

    ------IMPORTANT------
    SYNTAX--->lock(m1,m2,m3,m4);


    ------WORKFLOW--------
        1. ALL ARGUMETNS ARE LOCKED VIA A SEQUENCE OF CALLS TO lock(),try_lock() or unlock() ON EACH ARGUMENT.
        2. ORDER OF LOCKING IS NOT DEFINED AS IT WOULD TRY TO LOCK PROVIDED MUTEX IN ANY ORDER AND ENSURE THAT THERE IS NO DEADLOCK.
        3. IT IS A BLOCKING CALL.

    [EXAMPLE:1] --> NO DEADLOCK.
    {
        THREAD 1            THREAD 2
        lock(m1,m2);        lock(m1,m2);

    }

    [EXAMPLE:2] --> NO DEADLOCK
    {

        THREAD 1            THREAD 2
        lock(m1,m2);        lock(m2,m1);

    }

    [EXAMPLE:3] --> NO DEADLOCK
    {
        THREAD 1                THREAD 2
        lock(m1,m2,m3,m4);      lock(m3,m4);
                                lock(m1,m2);
    

    }
                            
    [EXAMPLE:4] ---> YES, THE BELOW CAN BE A DEADLOCK
    {
        THREAD 1                THREAD 2
        lock(m1,m2);            lock(m3,m4);
        lock(m3,m4);            lock(m1,m2);
    
    }
        
*/
#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>
using namespace std;
using namespace std::chrono;

mutex m1,m2,m3,m4;

void task_a()
{
    while(1)
    {
        lock(m1,m2);
        cout<<"Task A executed \n";
        m1.unlock();
        m2.unlock();
    }
}

void task_b()
{
    while(1)
    {
        lock(m2,m1);
        cout<<"Task B executed \n";
        m1.unlock();
        m2.unlock();
    }
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(task_a);

    auto start_t2=high_resolution_clock::now();
    thread t2(task_b);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Time taken by the thread t1 to execute is ---> "<<duration_t1.count()<<"\n";

    cout<<"Time taken by the thread t2 to execute is --->"<<duration_t2.count()<<"\n";

    return(0);
}