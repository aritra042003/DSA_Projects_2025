// file: simple_search_engine.cpp
#include <bits/stdc++.h>
using namespace std;

struct Engine {
    vector<string> docs;
    unordered_map<string, unordered_map<int,int>> index; // term -> (docID -> freq)

    static vector<string> tokenize(const string &s) {
        vector<string> out; string w;
        for (char c : s) {
            if (isalnum(c)) w += tolower(c);
            else if (!w.empty()) { out.push_back(w); w.clear(); }
        }
        if (!w.empty()) out.push_back(w);
        return out;
    }

    void addDoc(const string &doc) {
        int id = docs.size();
        docs.push_back(doc);
        auto toks = tokenize(doc);
        for (auto &t : toks) index[t][id]++; // TF
    }

    vector<pair<int,double>> query(const string &q) {
        auto toks = tokenize(q);
        unordered_map<int,double> score;
        for (auto &t : toks) {
            if (index.find(t) == index.end()) continue;
            for (auto &p : index[t]) {
                score[p.first] += p.second; // simple sum TF
            }
        }
        vector<pair<int,double>> res;
        for (auto &p : score) res.push_back(p);
        sort(res.begin(), res.end(), [](auto &a, auto &b){ return a.second > b.second; });
        return res;
    }
};

int main(){
    Engine eng;
    eng.addDoc("The quick brown fox jumps over the lazy dog");
    eng.addDoc("Quick startup for developers in the tech world");
    eng.addDoc("How to implement a search engine in C++");

    string q;
    cout<<"Enter query: ";
    getline(cin,q);
    auto hits = eng.query(q);
    cout<<"Top results:\n";
    for (auto &p : hits) {
        cout<<"Doc "<<p.first<<" (score "<<p.second<<"): "<<eng.docs[p.first]<<"\n";
    }
}
