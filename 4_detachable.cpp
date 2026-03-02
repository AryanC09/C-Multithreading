
// DETACH NOTES
    // 0 This is used to detach newly created thread from the parent thread
    // 1 if we have deattached the thread and the main function is returning then the deattached thread execution is suspended 
    // 2 double detach also terminates the program hence before 
        //deattaching the thread need to find out weather the thread is deattachable or not 
    // 3 join() or detach() should be called on the thread object because , otherwise during the thread object's destructor call 
        //it will terminate the program because inside the thread it still checks if the thread is joinable or not if yes then terminates the program
#include<bits/stdc++.h>
#include<thread>
#include<chrono>
using namespace std;
void func(int x)
{
    while(x--)
    cout<<x<<"\n";
    this_thread::sleep_for(chrono::seconds(5));
}
int main()
{
    thread t1(func,10);
    cout<<"Program counter before the execution of the thread.....\n";
    t1.detach();
    // if(t1.joinable())
    //     t1.detach();
    cout<<"Program counter after the execution of the thread...\n";
   // this_thread::sleep_for(chrono::seconds(5)); after placing this eait or sleep condition the current thread main sleeps for 5 seconds after completing its execution and in the meantime os runs the thread t1
    return(0);
}
// The output varies because what happens is :
// OS takes time to create the thread t1 after creating it executes the main thread since the execution of the main thread get completed it don't wait for the completion of the t1 thread thereafter 