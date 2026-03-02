/*
📘 What’s Happening in Your Code
Main thread creates a promise<ull>

cpp
promise<ull> OddSum;
Think of this as an empty box.

Only one thread (the producer) can put something inside this box.

Main thread calls get_future()

cpp
future<ull> OddFuture = OddSum.get_future();
This gives you a ticket (the future) that is linked to the box.

You can’t see inside yet, but this ticket guarantees you’ll eventually get whatever is placed in the box.

Worker thread runs findOdd

cpp
thread t1(findOdd, move(OddSum), start, end);
The worker thread calculates the sum of odd numbers.

When done, it calls:

cpp
OddSumPromise.set_value(OddSum);
This is like the worker putting the result into the box.

Main thread waits with the future

cpp
cout << OddFuture.get() << endl;
The main thread uses its ticket to open the box.

If the worker hasn’t finished yet, the main thread waits (blocks).

Once the worker fills the box, the main thread immediately gets the value

🔑 Analogy: Restaurant Order
Promise = Chef’s commitment  
The chef promises to cook your meal. He has a special tray reserved for your dish.

Future = Customer’s receipt  
You get a receipt when you order. This receipt is linked to the tray — it guarantees you’ll get your meal once it’s ready.

Chef (worker thread) cooks the dish and places it on the tray (set_value).

Customer (main thread) waits with the receipt (get()).

If the dish isn’t ready, you wait.

Once the dish is served, you collect it using your receipt.

🎯 Key Insight
Promise: The producer side — sets the value once.

Future: The consumer side — retrieves the value, blocking until it’s ready.

Together, they synchronize work between threads without polling or manual signaling
*/
#include<iostream>
#include<thread>
#include<chrono>
#include<future>
#include<algorithm>
using namespace std;
using namespace std::chrono;
typedef long long ull;

void findOdd(promise<ull>&& OddSumPromise,ull start,ull end)
{
    ull OddSum=0;
    for(ull i=start;i<=end;i++)
    {
        if(i&1)
        OddSum+=i;
    }
    OddSumPromise.set_value(OddSum);
}
int main()
{
    ull start =0, end =1900000;

    promise<ull> OddSum;

    future<ull> OddFuture = OddSum.get_future();

    cout<<"Thread Created !!"<<endl;

    auto start_t1=high_resolution_clock::now();

    thread t1(findOdd,move(OddSum),start,end);

    cout<<"Waiting for Result!! "<<endl;

    cout<<"OddSum : "<<OddFuture.get()<<endl;

    auto partial_halt=high_resolution_clock::now();

    auto duration=duration_cast<microseconds>(partial_halt-start_t1);

    cout<<"Time taken to full fill the promise is -->"<<duration.count()<<"\n";

    cout<<"Completed!!"<<endl;

    t1.join();

    return(0);

}