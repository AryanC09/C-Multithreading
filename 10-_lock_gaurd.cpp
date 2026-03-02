/*
    LOCK GAURD
    // NOTES
    0---> It is a very light weight wrapper for owning mutex on scoped basis.
    1---> It acquires mutex lock the moment you create the object of lock_gaurd.
    2---> It automatically removes the lock while goes out of scope.
    3---> lock_gaurd<mutex> lock(m) cannot be explicitly unlocked.
    4---> lock_gaurd<mutex> lock(m) cannot be copied.

*/

#include<iostream>
#include<thread>
#include<chrono>
#include<mutex>
using namespace std;
using namespace std::chrono;
mutex m1;
int buffer=0;
void task(int t,int var)
{
    cout<<"Thread [---t"<<t<<"---]"<<"\n";
    lock_guard<mutex>lock(m1);
    for(int i=0;i<var;i++)
    {
        //lock_guard<mutex>lock(m1);
        buffer+=1;
        //cout<<"Thread {---t"<<t<<"----} Entered critical section and updated the buffer to "<<buffer<<"\n\n"; // The reason behind the correct value of the critical section is due to this output operation for which either of the thread t1 or t2 goes 
    }
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(task,1,100000);

    auto start_t2=high_resolution_clock::now();
    thread t2(task,2,100000);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Time for which thread t1 executed is ---> "<<duration_t1.count()<<"\n";

    cout<<"Time for which thread t2 executed is ---> "<<duration_t2.count()<<"\n";

    cout<<"The value of buffer after t1 and t2 update it completely  ---> "<<buffer<<"\n";

    return(0);


}