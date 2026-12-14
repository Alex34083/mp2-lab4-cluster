#include "cluster.h"
#include <iostream>
#include <iomanip>
int main() {
    try {
        int T,k,S; double q;
        std::cout << "Enter T (10-1000), k (1-64), S (5-50), q (0-1]: ";
        if(!(std::cin>>T>>k>>S>>q)) throw std::invalid_argument("Invalid input");
        auto s=Simulate(T,k,S,q,std::random_device{}());
        std::cout << "Arrived: "<<s.arrived<<"\nRejected: "<<s.rejected<<"\nCompleted: "<<s.completed<<"\nQueued: "<<s.queued<<"\nUtilization: "<<std::fixed<<std::setprecision(2)<<s.utilization<<"%\nIdle ticks: "<<s.idle<<"\nStill running: "<<s.running<<'\n';
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
