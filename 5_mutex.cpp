// race condtion 
// 0 in this particular conditon two or more threads race over to get the acess to modify a critical section
#include<iostream>
#include<chrono>
#include<thread>
#include<mutex>
using namespace std;
using namespace std::chrono;
typedef long long ll;
ll sum=0;
mutex m;
void addMoney()
{
    for(ll i=0;i<1000000;i++)
    {
        m.lock();
        sum+=1; // this is the critical section as it is the section or the data member that need to be updated by thread t1 and t2 
        m.unlock();// if updated simultaneously it can make the value of the --->sum<--- unconsistent 
    } 
}

int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(addMoney);
    auto start_t2=high_resolution_clock::now();
    thread t2(addMoney);
    t1.join();
    auto stop_t1=high_resolution_clock::now();
    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<milliseconds>(stop_t1-start_t1);
    auto duration_t2=duration_cast<milliseconds>(stop_t2-start_t2);

    cout<<"Time taken by the thread t1 to get executed is -> "<<duration_t1.count()<<"\n--------\n";


    cout<<"Time taken by the thread t2 to get executed is -> "<<duration_t2.count()<<"\n---------\n";

    cout<<"Value of the amount is as follow -> "<<sum<<"\n";

    return(0);
}
/*Flow of the program 
0.Global variable [sum] is defined with a value 0.

1. From line 12 to 21 a function [addMoney] is being defined which adds 1 to the global variable [sum] 100000 times

2 At line 26 a thread object t1 is created to parallely execute the function [addMoney], 
  via this thread object we can control the execution path using the functions like join(),
  joinable(),detach().

3 At line 32 another thread object t2 get associated with the function [addMoney] , this thread[t1] acts
    as a handler/controller to communicate with this parallely executing process scheduled by the os;

4 Since the function [addMoney] is called 2 times the value of sum must be 2000000 but it gives result 1105289 which is less than the desired sum

5. This because both the threads tries to update the value of the global variable [sum] , the os gives cpu to the individual thread one by one using context switching 
*/