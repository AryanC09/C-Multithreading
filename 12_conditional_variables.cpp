/*
    TOPIC:CONDITIONAL VARIABLE IN C++ THREADING

    IMPORTANT: CONDITIONAL VARIABLE ARE USED FOR TWO PURPOSES
        A-->NOTIFY OTHER THREADS
        B-->WAIT FOR SOME CONDTIONS
    
    1--> CONDITIONAL VARIABLE ALLOWS RUNNING THREADS TO WAIT ON SOME CONDITIONS AND ONCE THOSE CONDITIONS ARE MET THE WAITING THREAD IS NOTIFIED USING
        A--> notify_one().
        B--> notify_all().
    
    2--> MUTEX IS REQUIRED FOR THE USE OF CONDITIONAL VARIABLE.

    3--> FOR INSTANCE SOME THREAD WANT TO WAIT ON SOME CONDITION THEN IT HAS TO DO THESE THINGS
        A--> ACQUIRE THE MUTEX LOCK USING unique_lock<mutex> lock(m);
        B--> EXECUTE [wait].[wait for],[wait_until].THE WAIT OPERATIONS ATOMICALLY RELEASE THE MUTEX AND SUSPEND THE EXECUTION OF THE THREAD
        C--> WHEN THE CONDITION VARIABLE IS NOTIFIED,THE THREAD IS AWAKENED ,AND THE MUTEX IS ATOMICALLY REACQUIRED THE THREAD SHOULD THEN CHECK THE CONDITION AND RESUME WAITING  IF THE WAKE UP WAS SPURIOUS

*/

#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>
#include<condition_variable>
using namespace std;
using namespace std::chrono;
typedef long long ll;
ll balance =0;
condition_variable cv;
mutex m;
void addMoney(ll money)
{
    unique_lock<mutex> lock(m);
    balance+=money;
    cout<<"Amount Added and the Current Balance is -> "<<balance<<"\n";
    cv.notify_one();
}

void withdrawMoney(ll money)
{
    unique_lock<mutex> ul(m);
    cv.wait(ul,[]{return(balance==0?false:true);});
    if(balance>=money)
    {
        balance-=money;
        cout<<"Amount Deducted---> "<<money<<"\n";
        cout<<"Amount Remaining---> "<<balance<<"\n";
    }
    else
    {
        cout<<"Amount Can't be deducted , balance less than "<<money<<"\n";
    }
    cout<<"Current Balance is --> "<<balance<<"\n";
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(addMoney,1000);

    auto start_t2=high_resolution_clock::now();
    thread t2(withdrawMoney,5000);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t1);
    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    cout<<"Time for the executoion of the thread t1-->"<<duration_t1.count()<<"\n";
    cout<<"Time for which the therad t2 executed -->"<<duration_t2.count()<<"\n";
    return(0);

}