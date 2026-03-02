#include<iostream>
#include<chrono>
#include<thread>
using namespace std;
// TYPE-1 passing Function pointer 
void fun(int x)
{
    while(x--)
    cout<<x<<"\n";
}

// TYPE-2 lambda function
auto func=[](int x){
    while(x--)
    cout<<x<<"\n";
};

//TYPE-3 passing functor
class Base{
    public:
    void operator ()(int x)
    {
        while(x--)
        cout<<x<<"\n";
    }
};

// Type-4 passing non-static member function
class nsmf{
    public:
    void run(int x){
        while(x--)
        cout<<x<<"\n";
    }
};

// Type-5 passing static member function
class type{
    public:
    static void run(int x)
    {
        while(x--)
        cout<<x<<"\n";
    }
};
int main()
{
    cout<<"\nType 1 starting function pointer.....\n";

    //TYPE-1 using function pointer
    thread t1(fun,10);
    t1.join();// synchronise the main thread and the child thread t1;

    cout<<"\nType 2 starting lambda pointer .......\n";

    //TYPE-2 using the lambda function lambda function can directly be passed to the thread object t1
    thread t2([](int x){
    while(x--)
    cout<<x<<"\n";
},10);
    t2.join();

    cout<<"\n Type-3 starting functor......\n";

    // TYPE-3 using the functor 
    thread t3(Base(),10);
    t3.join();

    cout<<"\n Type-4 starting non-static-member function \n";

    // TYPE-4 non static member function
    nsmf b;
    thread t4(&nsmf::run,&b,10);
    t4.join();
    
    cout<<"\n Type 5 static member function starting.....\n";
    //TYPE-5 static member function
    thread t5(&type::run,10);
    t5.join();

    return(0);
}