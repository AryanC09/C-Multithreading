/*
    PRODUCER  CONSUMER OR BOUNDED BUFFER PROBLEM

    THE PROBLEM STATEMENT
        1.  Producer will produce and consumer will consume with synchronisation of a common buffer.
        2.  Until producer thread produces any data consumer thread can't consume .
        3.  Threads will use condition_variable to notify each other .
        4.  We need mutex if we use condition_variable because CV waits on mutex.
        5.  This is one of the example of producer consumer problem.

    --------PRODUCER THREAD STEPS---------
    1.  Lock mutex,if sucess then go ahead otherwise waits for mutex to get free.
    2.  Check if buffer is full and if it is full then unlock mutex and sleep , if not then go ahead and produce.
    3.  Insert item in buffer.
    4.  Unlock mutex.
    5.  Notify consumer.

    --------CONSUMER THREAD STEPS----------
    1.  Lock mutex , if success then go ahead otherwise wait for mutex to get free.
    2.  Check if buffer is empty and it is then unlock the mutex and sleep,if not then go ahead and consume.
    3.  Consume item from buffer.
    4.  Unlock mutex.
    5.  Notify producer.

    ---------IMPORTANT---------
    [Producer and Consumer have to notify each other upon completion of their job]
*/
#include<iostream>
#include<thread>
#include<chrono>
#include<mutex>
#include<future>
#include<algorithm>
#include<deque>
#include<condition_variable>
typedef long long ll;
using namespace std;
using namespace std::chrono;
deque<int> buffer;
const unsigned int maxBufferSize=50;
condition_variable cond;
mutex mu;
bool done=false;
void producer(int val)
{
    while(val)
    {
        unique_lock<mutex> locker(mu);
        cond.wait(locker,[](){return(buffer.size()<maxBufferSize?(true):(false));});
        buffer.push_back(val);
        cout<<"Produced: "<<val<<endl;
        val--;
        locker.unlock();
        cond.notify_one();

    }
    done=true;
}

void consumer()
{
    while((!buffer.empty())||(!done))
    {
        unique_lock<mutex> locker(mu);
        cond.wait(locker,[](){return(buffer.size()>0?(true):(false));});
        int val=buffer.back();
        buffer.pop_back();
        cout<<"Consumed: "<<val<<"\n";
        locker.unlock();
        cond.notify_one();
    }
}
int main()
{
    auto start=high_resolution_clock::now();
    thread t1(producer,100);


    thread t2(consumer);

    t1.join();


    t2.join();
    auto stop=high_resolution_clock::now();

    auto duration=duration_cast<microseconds>(stop-start);

    cout<<"Time taken by consumer thread to complete its execution is --> "<<duration.count()<<"\n";
    
    return(0);
}
