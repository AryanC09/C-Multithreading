/*
    binary_semaphore smphSignalMainToThread{0};  // main  → thread signal
binary_semaphore smphSignalThreadToMain{0};  // thread → main  signal
```

Both start at **0**, meaning both are in the locked/unavailable state. Nobody can acquire either one until someone explicitly releases it. This is intentional — it forces a strict ordering of events.

---

## Code Flow — Step by Step
```
MAIN THREAD                          WORKER THREAD
────────────────────────────────────────────────────────
thread thrWorker(ThreadProc)  →→→  [thread spawned, starts running]
                                    smphSignalMainToThread.acquire()
                                    [VALUE=0, so BLOCKS here — waiting]

cout << "[main] Send the signal"
smphSignalMainToThread.release()
[VALUE: 0→1, worker unblocks]  →→→  [acquire() returns, VALUE: 1→0]
                                    cout << "[Thread] Got the signal"
                                    sleep_for(1 second)

smphSignalThreadToMain.acquire()
[VALUE=0, MAIN BLOCKS here]
                                    cout << "[Thread] Send the signal"
                                    smphSignalThreadToMain.release()
                                    [VALUE: 0→1, main unblocks]

[acquire() returns, VALUE: 1→0]
cout << "[main] Got the signal"
thrWorker.join()
return 0
*/

#include<chrono>
#include<iostream>
#include<semaphore>
#include<thread>
using namespace std;
using namespace std::chrono;

binary_semaphore
smphSignalMainToThread{0},
smphSignalThreadToMain{0};

void ThreadProc()
{
    smphSignalMainToThread.acquire();

    cout<<"[Thread] Got the siganl \n";

    this_thread::sleep_for(seconds(1));

    cout<<"[Thread] Send the Signal\n";

    smphSignalThreadToMain.release();
}

int main()
{
    thread thrWorker(ThreadProc);

    cout<<"[main] Send the signal \n";

    smphSignalMainToThread.release();

    smphSignalThreadToMain.acquire();

    cout<<"[main] Got the signal \n";

    thrWorker.join();

    return(0);
}

