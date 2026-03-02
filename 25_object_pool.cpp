#include<iostream>

#include<vector>

#include<thread>

#include<chrono>

#include<functional>

#include<sstream>

#include<mutex>

#include<queue>

#include<condition_variable>

using namespace std;

using namespace std::chrono;

string get_thread_id()
{
    auto myid = this_thread::get_id();

    stringstream ss;

    ss<<myid;

    string mystr=ss.str();

    return mystr;
}

class Object
{
    public:
        int _num;
        Object(int num) : _num {num} {} // constructor of the Object ;
        void doSomething() { cout<<"Object doing something .\n";}
};

class ObjectPool
{
    public:
        queue<shared_ptr<Object>> pool;
        int poolSize;
        mutex mutex_;
        ObjectPool(int size): poolSize(size)
        {
            cout<<"Object Pool Constructed \n ";
            for(int i=0;i<poolSize;i++)
            pool.push(make_shared<Object>(Object(i))); // object(i) creates an object wiht id [i] i.e the object number created 
        }

        shared_ptr<Object> acquireObject()
        {
            unique_lock<mutex> lock(mutex_);
            if(!pool.empty())
            {
                auto obj=pool.front();
                printf("Thread %s acquired object : %d\n",get_thread_id().c_str(),obj->_num);
                pool.pop();
                return obj;
            }
            return nullptr;
        }
        void releaseObject(shared_ptr<Object> obj){
            unique_lock<mutex> lock(mutex_);
            printf("Thread %s released object : %d\n",get_thread_id().c_str(),obj->_num);
            pool.push(obj);
        }
        ~ObjectPool()
        {cout<<"Object Pool was destructed \n ";}
};

void worker(ObjectPool & pool)
    {
        for(int i=0;i<15;++i)
        {
        auto obj = pool.acquireObject();
        if(obj)
        {
            // Simulate some work

            int worked_for = rand()%100;
            this_thread::sleep_for(milliseconds(worked_for));
            pool.releaseObject(obj);
        }
        else
        {
            printf("Thread %s failed to acquire object\n" , get_thread_id().c_str());
        }
        }
    }

int main()
{
    ObjectPool pool(3); // Create a pool with maximum size of 3

    vector<thread> workers;// worker list will be stored here ;

    int workers_count=5; // the count of thread you want

    for(int i=0;i<workers_count;i++)
    workers.emplace_back(worker,ref(pool));

    for(int i=0;i<workers_count;i++)
    workers[i].join();

    return(0);

}
