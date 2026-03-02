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