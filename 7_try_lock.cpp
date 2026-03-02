/*
1--> std::try_lock() tries to lock all the lockable objects passed in it one by one in given order
    SYNTAX std::try_lock(m1,m2,m3,m4...mn);
2--> On sucess this function returns [-1] otherwise it will return 0-based mutex object's index number which it could not lock.
3--> If it fails to lock any of the mutex then it wil release all the mutex it locked before 
4--> If a call to try_lock results in exception, unlock is called for all locked objects before rethrowing.    

*/
#include<iostream>
#include<mutex>
#include<thread>
#include<chrono>
using namespace std;
using namespace std::chrono;
int X=0,Y=0,XplusY=0;
bool doneX=false,doneY=true;
mutex m1,m2;
void doSomeWorkForSeconds(int second)
{
    this_thread::sleep_for(chrono::seconds(second));
}

void incrementXY(int& var, mutex& m,const char* desc,bool & doneflag)
{
    for(int i=0;i<10000;i++)
    {
        m.lock();
        var+=1;
        cout<<" Variable updated --> "<<desc<<" value of the vaiable after updation ---> "<<var<<"\n";
        m.unlock();
        //doSomeWorkForSeconds(1);
        //this_thread::sleep_for(seconds(1));
    }
    doneflag=true;
}
void consumeXY()
{
    while(!(doneX&doneY))
    {
        int lockResult = try_lock(m1,m2);
        if(lockResult== -1)
        {
            if((X!=0)||(Y!=0))
            {
                XplusY+=(X+Y);
                X=Y=0;
                cout<<"X + Y--> "<<XplusY<<"\n";
            }
            m1.unlock();
            m2.unlock();
        }
    }
}
int main()
{
    auto start_t1=high_resolution_clock::now();
    thread t1(incrementXY,ref(X),ref(m1),"X",ref(doneX));


    auto start_t2=high_resolution_clock::now();
    thread t2(incrementXY,ref(Y),ref(m2),"Y",ref(doneY));


    auto start_t3=high_resolution_clock::now();
    thread t3(consumeXY);

    t1.join();
    auto stop_t1=high_resolution_clock::now();

    t2.join();
    auto stop_t2=high_resolution_clock::now();

    t3.join();
    auto stop_t3=high_resolution_clock::now();

    auto duration_t1=duration_cast<microseconds>(stop_t1-start_t2);

    auto duration_t2=duration_cast<microseconds>(stop_t2-start_t2);

    auto duration_t3=duration_cast<microseconds>(stop_t3-start_t3);

    cout<<"time duration for which thread t1 ran is ---> "<<duration_t1.count()<<"\n";

    cout<<"time duration for which thread t2 ran is ---> "<<duration_t2.count()<<"\n";

    cout<<"time duration for which thread t3 ran is ---> "<<duration_t3.count()<<"\n";


    cout<<"X+Y-> "<<XplusY<<"\n";

    return(0);
}
