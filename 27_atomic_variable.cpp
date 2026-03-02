#include<iostream>

#include<thread>

#include<mutex>

using namespace std;

using namespace std::chrono;

typedef long long ll;

ll counter=0;

atomic<ll> timed;

void task()
{
    for(int i=0;i<100000;i++)
    {
        counter+=1;
        timed+=1;

    }    
}

int main()
{
    thread t1(task);
    thread t2(task);

    t1.join();
    t2.join();

    cout<<"Value of non atomic variable --> "<<counter<<"\n";
    cout<<"Value of atomic variable --> "<<timed<<"\n";
    return(0);
}