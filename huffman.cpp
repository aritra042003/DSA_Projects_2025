// file: huffman.cpp
#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch; int freq;
    Node *l,*r;
    Node(char c,int f): ch(c),freq(f),l(nullptr),r(nullptr) {}
};
struct Cmp {
    bool operator()(Node* a, Node* b) const { return a->freq > b->freq; }
};

void buildCodes(Node* root, string s, unordered_map<char,string>&mp){
    if(!root) return;
    if(!root->l && !root->r) mp[root->ch] = s;
    buildCodes(root->l, s+"0", mp);
    buildCodes(root->r, s+"1", mp);
}

string encode(const string &text, unordered_map<char,string>&mp){
    string out;
    for(char c: text) out += mp[c];
    return out;
}

string decode(Node* root, const string &bits){
    string out; Node* cur = root;
    for(char b: bits){
        cur = (b=='0') ? cur->l : cur->r;
        if(!cur->l && !cur->r){ out.push_back(cur->ch); cur=root; }
    }
    return out;
}

int main(){
    string text = "this is an example for huffman encoding";
    unordered_map<char,int> freq;
    for(char c: text) freq[c]++;

    priority_queue<Node*, vector<Node*>, Cmp> pq;
    for(auto &p: freq) pq.push(new Node(p.first,p.second));
    while(pq.size() > 1){
        Node* a = pq.top(); pq.pop();
        Node* b = pq.top(); pq.pop();
        Node* parent = new Node('#', a->freq + b->freq);
        parent->l = a; parent->r = b;
        pq.push(parent);
    }
    Node* root = pq.top();
    unordered_map<char,string> codes;
    buildCodes(root, "", codes);
    cout<<"Codes:\n";
    for(auto &p: codes) cout<<p.first<<": "<<p.second<<"\n";

    string enc = encode(text, codes);
    cout<<"Encoded bitstring length: "<<enc.size()<<"\n";
    string dec = decode(root, enc);
    cout<<"Decoded equals original? "<<(dec==text ? "YES":"NO")<<"\n";
}
