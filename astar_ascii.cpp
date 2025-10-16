// file: astar_ascii.cpp
#include <bits/stdc++.h>
using namespace std;
using pii = pair<int,int>;
struct Node {
    int r,c; int g,h;
    Node(int r_,int c_,int g_,int h_):r(r_),c(c_),g(g_),h(h_){}
    int f() const { return g+h; }
};
int dr[4] = {-1,1,0,0}, dc[4] = {0,0,-1,1};

int heuristic(pii a, pii b){ return abs(a.first-b.first)+abs(a.second-b.second); }

vector<pii> astar(const vector<string>&grid, pii start, pii goal){
    int R = grid.size(), C = grid[0].size();
    vector<vector<int>> g(R, vector<int>(C, INT_MAX));
    vector<vector<pii>> parent(R, vector<pii>(C, {-1,-1}));
    auto cmp = [](const Node &a, const Node &b){ if (a.f()==b.f()) return a.g>b.g; return a.f()>b.f(); };
    priority_queue<Node, vector<Node>, decltype(cmp)> open(cmp);
    g[start.first][start.second] = 0;
    open.emplace(start.first, start.second, 0, heuristic(start,goal));

    while(!open.empty()){
        Node cur = open.top(); open.pop();
        if (cur.r==goal.first && cur.c==goal.second) break;
        if (cur.g != g[cur.r][cur.c]) continue; // stale
        for (int k=0;k<4;k++){
            int nr=cur.r+dr[k], nc=cur.c+dc[k];
            if (nr<0||nr>=R||nc<0||nc>=C) continue;
            if (grid[nr][nc]=='#') continue;
            int ng = cur.g+1;
            if (ng < g[nr][nc]){
                g[nr][nc]=ng;
                parent[nr][nc]={cur.r,cur.c};
                open.emplace(nr,nc,ng,heuristic({nr,nc},goal));
            }
        }
    }
    // reconstruct
    vector<pii> path;
    if (g[goal.first][goal.second]==INT_MAX) return path;
    for (pii at = goal; at.first!=-1; ){
        path.push_back(at);
        at = parent[at.first][at.second];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main(){
    vector<string> grid = {
        "S..#......",
        "....#.....",
        "..##......",
        "......##..",
        "...#.....G"
    };
    pii start,goal;
    for(int r=0;r<grid.size();r++) for(int c=0;c<grid[0].size();c++){
        if(grid[r][c]=='S') start={r,c};
        if(grid[r][c]=='G') goal={r,c};
    }
    auto path = astar(grid,start,goal);
    // ascii draw
    vector<string> out = grid;
    for(auto &p: path){
        if (out[p.first][p.second] == '.' ) out[p.first][p.second] = '*';
    }
    for(auto &row: out) cout<<row<<"\n";
    cout<<"Path length: "<<path.size()<<"\n";
}
