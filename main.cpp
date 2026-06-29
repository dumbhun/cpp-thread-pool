#include<iostream>
#include<vector>
#include<queue>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<functional>

using namespace std;

using Task = function<void()>;
 class Threadpool{
    private:
    vector<thread>workers;
    queue<Task>tasks;
    mutex queuemutex;
    condition_variable condition;
   bool stop;
   void workerloop(){
    
     while(true){
          Task curr;
          {
            unique_lock<mutex> lock(queuemutex);
            while(!stop&&tasks.empty()){
              condition.wait(lock);
            }
            if(stop&&tasks.empty()){
              return;
            }
            curr = tasks.front();
            tasks.pop();
          }
          curr();
     }
   }
   public:
    Threadpool(size_t numthreads){
         stop = false;
         for(size_t i=0;i<numthreads;i++){
          workers.push_back(thread(&Threadpool::workerloop,this));
         }
    }

    void enqueue(Task task){
        {
          unique_lock<mutex>lock(queuemutex);
          tasks.push(task);

        }
        condition.notify_one();
    }
    ~Threadpool(){
      {
        unique_lock<mutex>lock(queuemutex);
         stop = true;
      }
      condition.notify_all();
      for(int i=0;i<workers.size();i++){
        workers[i].join();
      }
    }

 };

 int main(){
   cout<<"Starting Thread Pool...\n";
   Threadpool pool(4);
   for(int i=1;i<=8;i++){
    pool.enqueue([i]{
      cout<<"Executing task "<<i<<"\n";
    });
   }
   this_thread::sleep_for(chrono::seconds(1));
   return 0;
 }