#include<bits/stdc++.h>

using namespace std;

class Customer
{
    private:
        string name;
        int balance;

    public:
        Customer(string name,int balance)
        {
            this->name=name;
            this->balance=balance;
        }

        void GetData()
        {
            cout<<"Customer's Name --> "<<name<<"\nCustomer's balance -->"<<balance<<"\n";
        }
};
once_flag flag;
Customer* getInstance(string name,int balance)
{
    static Customer* instance;
    call_once(flag,[&]{
        instance=new Customer(name,balance);
    });
    return(instance);
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // Customer* obj1=thread t1(getInstance,"Aryan",10000000); NOT A CORRECT METHOD TO GET AN OUTPUT IN RETURN FROM THE THREAD
    auto fut1=async(launch::async,getInstance,"Aryan",100000000);
    Customer* obj1=fut1.get();
    obj1->GetData();

    auto fut2=async(launch::async,getInstance,"Nayra",1000000);
    Customer* obj2=fut2.get();
    obj2->GetData();

    return(0);
}

/*
🔎 Your Code Explained
cpp
once_flag flag;

Customer* getInstance(string name,int balance) {
    static Customer* instance;
    call_once(flag,[&]{
        instance = new Customer(name,balance);
    });
    return instance;
}
once_flag flag; → A synchronization primitive that works with std::call_once.

static Customer* instance; → Ensures the pointer persists across calls.

call_once(flag, ...) → Guarantees the lambda runs only once, even if multiple threads call getInstance simultaneously.

instance = new Customer(name, balance); → The first call initializes the singleton. Later calls ignore new parameters and return the same object.

In main
cpp
auto fut1 = async(launch::async, getInstance, "Aryan", 100000000);
Customer* obj1 = fut1.get();
obj1->GetData();

auto fut2 = async(launch::async, getInstance, "Nayra", 1000000);
Customer* obj2 = fut2.get();
obj2->GetData();
std::async runs getInstance in parallel threads.

fut1.get() and fut2.get() retrieve the pointer.

Both calls return the same singleton object (the one created first with "Aryan", 100000000").

Output will always show Aryan’s data, proving the singleton is enforced.

✅ Key Takeaways
A thread‑safe singleton ensures only one object is created, even under concurrency.

Your code correctly uses std::call_once to enforce this.

Real‑life analogy: one master key for a vault.

Technical analogy: one shared configuration object for all threads.

In your example, even though you call getInstance twice with different arguments, only the first call matters — the singleton is already created.
*/