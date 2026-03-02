#include<iostream>

#include<thread>

#include<mutex>

#include<chrono>

using namespace std;

using namespace std::chrono;

mutex m1;

mutex m2;

void processData(int id)
{
    scoped_lock lock(m1,m2);
    cout<<"Thread "<<id<<": Processing data with mutex1 and mutex2 "<<endl;

}

int main()
{
    const int numThreads = 50;
    thread threads[numThreads];
    for(int i=0;i<numThreads;i++)
    threads[i]=thread(processData,i);
    
    // join threads
    for(int i=0;i<numThreads;i++)
    threads[i].join();

    return(0);
}