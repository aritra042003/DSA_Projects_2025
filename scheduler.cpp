// file: scheduler.cpp
#include <bits/stdc++.h>
using namespace std;

struct Job {
    int id;
    int arrival;
    int duration;
    int priority; // higher = more urgent
};

int main(){
    vector<Job> jobs = {
        {1,0,4,1}, {2,1,3,2}, {3,2,2,5}, {4,3,1,1}
    };
    // sort by arrival
    sort(jobs.begin(), jobs.end(), [](auto &a, auto &b){ return a.arrival < b.arrival; });

    int t = 0, i = 0;
    // priority queue by priority, tie-breaker arrival order (higher priority first)
    auto cmp = [](const Job &a, const Job &b){
        if (a.priority == b.priority) return a.arrival > b.arrival;
        return a.priority < b.priority;
    };
    priority_queue<Job, vector<Job>, decltype(cmp)> pq(cmp);
    cout<<"Scheduling order (time:job):\n";
    while (i < (int)jobs.size() || !pq.empty()) {
        if (pq.empty() && t < jobs[i].arrival) t = jobs[i].arrival;
        while (i < (int)jobs.size() && jobs[i].arrival <= t) {
            pq.push(jobs[i++]);
        }
        if (!pq.empty()) {
            Job cur = pq.top(); pq.pop();
            cout<<t<<": Job"<<cur.id<<" (prio="<<cur.priority<<", dur="<<cur.duration<<")\n";
            t += cur.duration; // run to completion
        }
    }
    return 0;
}
