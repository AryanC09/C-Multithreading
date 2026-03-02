#include<iostream>

#include<mutex>

#include<thread>

#include<chrono>

using namespace std;

using namespace std::chrono;

recursive_timed_mutex rtm;

void recursiveFunction(int count)
{
    if(rtm.try_lock_for(milliseconds(500)))
    {
        cout<<"Thread --> "<<this_thread::get_id()<<" is being locked at level "<<count<<"\n";

        if(count>0){
            recursiveFunction(count-1);
        }

        this_thread::sleep_for(milliseconds(100));
        rtm.unlock();
        cout<<"Thread --> "<<this_thread::get_id()<<" is being unlocked at level "<<count<<"\n";
    }
    else{
        cout<<"Thread "<<this_thread::get_id()<<" unlocked at level --> "<<count<<"\n";
    }
}

int main()
{
    thread t1(recursiveFunction,3);
    thread t2(recursiveFunction,3);

    t1.join();
    t2.join();

    return(0);
}
