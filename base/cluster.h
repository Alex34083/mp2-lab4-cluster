#pragma once
#include "queue.h"
#include <random>
#include <vector>
struct Task { int processors=0, remaining=0; };
struct Statistics { int arrived=0, rejected=0, completed=0, queued=0, running=0, idle=0; double utilization=0; };
inline Statistics Simulate(int T,int k,int S,double q,unsigned seed) {
    if(T<10||T>1000||k<1||k>64||S<5||S>50||!(q>0&&q<=1)) throw std::invalid_argument("Invalid parameters");
    TQueue<Task> queue(S); std::vector<Task> active; Statistics st;
    std::mt19937 rng(seed); std::bernoulli_distribution arrival(q);
    std::uniform_int_distribution<int> processors(1,k), duration(1,10);
    int busy=0; long long total=0;
    for(int tick=0;tick<T;++tick) {
        if(arrival(rng)) { ++st.arrived; Task task; task.processors=processors(rng); task.remaining=duration(rng); if(queue.IsFull()) ++st.rejected; else queue.Push(task); }
        for(auto it=active.begin();it!=active.end();) {
            if(--it->remaining==0) { busy-=it->processors; ++st.completed; it=active.erase(it); } else ++it;
        }
        while(!queue.IsEmpty() && queue.Front().processors<=k-busy) { Task task=queue.Pop(); busy+=task.processors; active.push_back(task); }
        total+=busy; if(!busy) ++st.idle;
    }
    st.queued=static_cast<int>(queue.Size()); st.running=static_cast<int>(active.size()); st.utilization=100.0*total/(T*k); return st;
}
