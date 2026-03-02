// JOIN NOTES
    // 0 Once a thread is started we wait for this thread to finish by calling join() function on thread object
    // 1 Calling join() function two time results in the program termination.
    // 2 if needed before joining we should check if thread is joinable or not. 

// DETACH NOTES
// 0 This is used to detach newly created thread from the parent thread
#include<iostream>
#include<chrono>
#include<thread>
using namespace std;
void func(int x)
{
    while(x--)
    cout<<x<<"\n";
    this_thread::sleep_for(chrono::seconds(3));
}
int main()
{
    thread t1(func,10);
    cout<<"Program counter moved ahead \n";
    t1.join();//asks the main thread to wait until t1 thread completes it execution
    //t1.join();// calling join function again results in the program termination without using joinable function
    if(t1.joinable())
        t1.join();
    cout<<" Program counter after the sucessful execution of the thead \n";
    return(0);
}