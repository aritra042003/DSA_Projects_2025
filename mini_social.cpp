// file: mini_social.cpp
#include <bits/stdc++.h>
using namespace std;

struct Social {
    int n;
    vector<unordered_set<int>> adj; // adjacency list (undirected or directed for follow)
    Social(int users): n(users), adj(users) {}
    void follow(int u,int v){ adj[u].insert(v); } // u follows v
    void unfollow(int u,int v){ adj[u].erase(v); }
    vector<int> mutualFriends(int u,int v){
        vector<int> res;
        for (int x : adj[u]) if (adj[v].count(x)) res.push_back(x);
        return res;
    }
    // BFS shortest path (degrees of separation)
    int shortestPath(int s,int t){
        if (s==t) return 0;
        vector<int> dist(n, -1); queue<int>q;
        dist[s]=0; q.push(s);
        while(!q.empty()){
            int u=q.front(); q.pop();
            for (int v: adj[u]){
                if (dist[v]==-1){ dist[v]=dist[u]+1; q.push(v); if(v==t) return dist[v]; }
            }
        }
        return -1;
    }
    // recommend friend-of-friend (simple score: count)
    vector<pair<int,int>> recommend(int u){
        unordered_map<int,int> score;
        for (int f: adj[u]){
            for (int fo: adj[f]) if (fo!=u && !adj[u].count(fo)) score[fo]++;
        }
        vector<pair<int,int>> out;
        for (auto &p: score) out.push_back({p.second,p.first});
        sort(out.rbegin(), out.rend());
        return out; // pairs of (score, user)
    }
};

int main(){
    Social s(6); // users 0..5
    s.follow(0,1); s.follow(0,2);
    s.follow(1,2); s.follow(1,3);
    s.follow(2,4); s.follow(3,4);
    s.follow(4,5);

    cout<<"Mutual friends of 0 and 1: ";
    for (int x: s.mutualFriends(0,1)) cout<<x<<" "; cout<<"\n";

    cout<<"Degrees between 0 and 5: "<<s.shortestPath(0,5)<<"\n";

    cout<<"Recommendations for 0:\n";
    for (auto &p: s.recommend(0)) cout<<"User "<<p.second<<" score="<<p.first<<"\n";
}
