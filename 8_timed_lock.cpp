/*
    NOTES [TIMED MUTEX]
    1--> Thread waits until specified duration elapses or lock is acquired , whichever comes first.
    2--> On seucessful lock acquisition returns true , otherwise returns false
*/
#include<iostream>
#include<chrono>
#include<thread>
#include<mutex>
using namespace std;
using namespace std::chrono;
int amount=0;
timed_mutex m;
void func(int i)
{
    for(int j=0;j<5;j++)
    {
        // if(m.try_lock_for(chrono::seconds(2)))
        // {   
        //     amount+=1;
        //     cout<<"Thread t"<<i<<" updates amount to ---> "<<amount<<"\n";
        //     this_thread::sleep_for(chrono::seconds(2));
        //     m.unlock();
        // }  
        auto now=steady_clock::now();
        if(m.try_lock_until(now +chrono::seconds(2))) // tells to wait thread until now + 2s timeline is reached in the near future 
        {   
            amount+=1;
            cout<<"Thread t"<<i<<" updates amount to ---> "<<amount<<"\n";
            this_thread::sleep_for(chrono::seconds(2));
            m.unlock();
        } 
        else
        cout<<"Thread t"<<i<<" couldn't enter the critical section and keeps the value of [amount] intact " <<"\n"; 
    }
}
int main()
{

    auto start_t1=high_resolution_clock::now();
    thread t1(func,1);

    auto start_t2=high_resolution_clock::now();
    thread t2(func,2);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Time taken by the thread t1 to execute is ---> "<<duration_t1.count()<<"\n";

    cout<<"Time taken by the thread t2 to execute is ---> "<<duration_t2.count()<<"\n";

    cout<<"amount -> "<<amount<<"\n";

    return(0);

}