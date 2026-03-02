#include<iostream>

#include<vector>

#include<queue>

#include<thread>

#include<functional>

#include<sstream>

#include<mutex>

#include<condition_variable>

using namespace std;

using namespace std::chrono;

class ThreadPool
{
    private:
        private:
        vector<thread> workers;
        queue<function<void()>> tasks;
        mutex queueMutex;
        condition_variable condition;
        bool stop;
    public:
        ThreadPool(size_t numThreads) : stop(false)
        {
            cout<<"CONSTRUCTOR RAN \n";
            for(size_t i=0;i<numThreads;++i)
            {
                workers.emplace_back([this]{
                    while(true){
                        unique_lock<mutex> lock(queueMutex);
                        condition.wait(lock,[this]{return stop||!tasks.empty();});
                        if(stop && tasks.empty())
                        return;
                        auto task = move(tasks.front());// Extract task from the tasks list
                        tasks.pop(); // Remove task from list as going to execute it
                        lock.unlock();// unlock mutex , another thread can accept the tasks.
                        task();// Run the task
                    }
                });
            }
            // This basically creates thread and stores it in vector workers each waiting until queue becomes non-empty
        }
        template<class F>
        void enqueue(F&& task)
        {
            unique_lock<mutex> lock(queueMutex);
            tasks.emplace(forward<F> (task));
            lock.unlock();
            condition.notify_one();
        }

        ~ThreadPool()
        {
            cout<<"DESTRUCTOR RAN \n";
            unique_lock<mutex> lock(queueMutex);
            stop=true;
            lock.unlock();
            condition.notify_all();
            for(thread& worker : workers)
            worker.join();
        }

};
string get_thread_id()
{
    auto myid = this_thread::get_id();
    stringstream ss;
    ss<<myid;
    string mystr=ss.str();
    return mystr;
}
int main()
{
    ThreadPool pool(4); // creates a Pool wiht N Number of threads

    cout<<"Thread Pool Created \n";

    cout<<"Enqueue (Assign) some tasks \n";

    for(int i=0; i<8; ++i)
    {
        pool.enqueue([i]{
            printf("Task %d %s executed by thread \n",i,get_thread_id().c_str());
            this_thread::sleep_for((seconds(1)));
        });
    }

    return(0);

}