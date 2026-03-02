#include<iostream>

#include<mutex>

#include<thread>

#include<chrono>

#include<semaphore>

#include<vector>

using namespace std;

using namespace std::chrono;

binary_semaphore signalProducerToConsumer{0},signalConsumerToProducer{1};

#define buff_size 5

int buffer[buff_size];

void producer()
{
    while(1)
    {
        signalConsumerToProducer.acquire();
        cout<<"Produced = ";
        for(int i=0;i<buff_size;i++)
        {
            buffer[i]=i*i;
            cout<<buffer[i]<<" ";
            this_thread::sleep_for(seconds(1));
        }
        signalProducerToConsumer.release();
    }
}

void consumer()
{
    while(1)
    {
        signalProducerToConsumer.acquire();
        cout<<"\nConsumer = ";
        for(int i=buff_size-1;i>=0;i--)
        {
            cout<<buffer[i]<<" ";
            buffer[i]=0;
            this_thread::sleep_for(seconds(1));
        }
        cout<<"\n";
        signalConsumerToProducer.release();
    }
}

int main()
{
    thread pr(producer);
    thread cn(consumer);
    pr.join();
    cn.join();
    return(0);
}