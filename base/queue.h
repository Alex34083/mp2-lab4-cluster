#pragma once
#include <vector>
#include <stdexcept>
template<class T> class TQueue {
    std::vector<T> data;
    size_t head=0, count=0;
public:
    explicit TQueue(size_t n): data(n) { if(!n) throw std::invalid_argument("Zero capacity"); }
    bool IsEmpty() const { return count==0; }
    bool IsFull() const { return count==data.size(); }
    size_t Size() const { return count; }
    void Push(const T& v) { if(IsFull()) throw std::overflow_error("Queue full"); data[(head+count)%data.size()]=v; ++count; }
    const T& Front() const { if(IsEmpty()) throw std::underflow_error("Queue empty"); return data[head]; }
    T Pop() { T v=Front(); head=(head+1)%data.size(); --count; return v; }
};
