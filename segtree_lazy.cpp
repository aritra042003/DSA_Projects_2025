// file: segtree_lazy.cpp
#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> tree, lazy;
    SegTree(int _n=0){ init(_n); }
    void init(int _n) { n = _n; tree.assign(4*n,0); lazy.assign(4*n,0); }
    void build(int node,int l,int r,const vector<int>&a){
        if(l==r){ tree[node]=a[l]; return; }
        int mid=(l+r)/2;
        build(2*node,l,mid,a);
        build(2*node+1,mid+1,r,a);
        tree[node]=tree[2*node]+tree[2*node+1];
    }
    void apply(int node,int l,int r,long long val){
        tree[node]+= (r-l+1)*val;
        lazy[node]+=val;
    }
    void push(int node,int l,int r){
        if(lazy[node]==0) return;
        int mid=(l+r)/2;
        apply(2*node,l,mid,lazy[node]);
        apply(2*node+1,mid+1,r,lazy[node]);
        lazy[node]=0;
    }
    void updateRange(int node,int l,int r,int ql,int qr,long long val){
        if(ql>r || qr<l) return;
        if(ql<=l && r<=qr){ apply(node,l,r,val); return; }
        push(node,l,r);
        int mid=(l+r)/2;
        updateRange(2*node,l,mid,ql,qr,val);
        updateRange(2*node+1,mid+1,r,ql,qr,val);
        tree[node]=tree[2*node]+tree[2*node+1];
    }
    long long queryRange(int node,int l,int r,int ql,int qr){
        if(ql>r || qr<l) return 0;
        if(ql<=l && r<=qr) return tree[node];
        push(node,l,r);
        int mid=(l+r)/2;
        return queryRange(2*node,l,mid,ql,qr)+queryRange(2*node+1,mid+1,r,ql,qr);
    }
};

int main(){
    vector<int> a = {1,3,5,7,9,11};
    int n = a.size();
    SegTree st(n);
    st.build(1,0,n-1,a);
    cout<<"Sum[1,3] = "<<st.queryRange(1,0,n-1,1,3)<<"\n"; // 3+5+7=15
    st.updateRange(1,0,n-1,1,4,10); // add 10 to indices 1..4
    cout<<"After add 10 to [1,4], Sum[1,3] = "<<st.queryRange(1,0,n-1,1,3)<<"\n";
}
