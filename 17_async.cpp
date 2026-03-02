// TOPIC: std::async
/*
    //NOTES
    1.It runs a function asynchronously (potentialy in a new thread) and returns a std::future that
        will hold the result.
    2.There a three launch policies for creating task
        a. std::launch::async
        b. std::launch::deferred
        c. std::launch::async | std::launch::defered

    //HOW IT WORKS 
    1. IT AUTOMATICALLY CREATES A THREAD (OR PICKS FROM INTERNAL THREAD POOL) AND A PROMISE OBJECT FOR US.
    2. THEN PASSES THE [std::promise] object to thread function and returns the associated future object for us.
    3. WHEN OUR PASSED ARGUMENTS FUNCTION EXITS THEN ITS VALUE WILL BE SET IN THIS PROMISE OBJECT,
        SO EVENTUALLY RETURN VALUE WILL BE AVAILABLE IN std::future object.

    // SIDE NOTES
    1.We can send functor and lambda function as a callback to std::async, it will work the same.

*/
#include<iostream>
#include<thread>
#include<chrono>
#include<algorithm>
#include<future>
using namespace std;
using namespace std::chrono;
typedef long long ull;

ull findOdd(ull start,ull end)
{
    ull OddSum=0;
    cout<<"Process Id of the parallely running thread is --> "<<getpid()<<"\n";
    cout<<"Thread id of the parallely running thread is --->"<<this_thread::get_id()<<"\n";
    for(ull i= start;i<=end;i++)
    {
        if((i&1))
        OddSum+=1;
    }
    return(OddSum);
}

int main()
{
    cout<<"Process_ID of the main thread is -->"<<getpid()<<"\n";
    cout<<"Thread Id of the main thread is -->"<<this_thread::get_id()<<"\n";

    ull start=0,end=190000000;


    cout<<"Thread created if policy is launch::async!! "<<endl;

    auto start_t1=high_resolution_clock::now();

    future<ull> OddSum=async(launch::async,findOdd,start,end);


    cout<<"Waiting for the result !! "<<endl;

    cout<<"OddSum --> "<<OddSum.get()<<endl;

    auto stop_t1=high_resolution_clock::now();

    auto duration=duration_cast<microseconds>(stop_t1-start_t1);

    cout<<"The parallel thread ran for -->"<<duration.count()<<"\n";

    cout<<"Completed !!"<<endl;

    return(0);
}