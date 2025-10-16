#include <bits/stdc++.h>
using namespace std;

// Trie Node definition
class TrieNode {
public:
    unordered_map<char, TrieNode*> children;
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
    }
};

// Trie class
class Trie {
private:
    TrieNode* root;

    // Helper function to collect all words from a given node
    void collectAllWords(TrieNode* node, string prefix, vector<string>& result) {
        if (node->isEndOfWord)
            result.push_back(prefix);

        for (auto& child : node->children)
            collectAllWords(child.second, prefix + child.first, result);
    }

public:
    Trie() {
        root = new TrieNode();
    }

    // Insert a word into the Trie
    void insert(string word) {
        TrieNode* current = root;
        for (char c : word) {
            if (current->children.find(c) == current->children.end())
                current->children[c] = new TrieNode();
            current = current->children[c];
        }
        current->isEndOfWord = true;
    }

    // Search if a word exists in the Trie
    bool search(string word) {
        TrieNode* current = root;
        for (char c : word) {
            if (current->children.find(c) == current->children.end())
                return false;
            current = current->children[c];
        }
        return current->isEndOfWord;
    }

    // Auto-complete suggestions for a given prefix
    vector<string> getAutoSuggestions(string prefix) {
        TrieNode* current = root;
        vector<string> result;

        // Navigate to the node representing the prefix
        for (char c : prefix) {
            if (current->children.find(c) == current->children.end())
                return {}; // prefix not found
            current = current->children[c];
        }

        // Collect all words starting from this prefix node
        collectAllWords(current, prefix, result);
        return result;
    }
};

// Main program
int main() {
    Trie trie;

    // Sample dictionary words
    vector<string> words = {
        "apple", "app", "application", "apply", "apt", "bat", "ball", "banana"
    };

    // Insert words into Trie
    for (string w : words)
        trie.insert(w);

    cout << "🔍 Enter a prefix to get suggestions: ";
    string prefix;
    cin >> prefix;

    vector<string> suggestions = trie.getAutoSuggestions(prefix);

    if (suggestions.empty())
        cout << "❌ No suggestions found for \"" << prefix << "\"\n";
    else {
        cout << "✅ Suggestions:\n";
        for (string s : suggestions)
            cout << "  - " << s << endl;
    }

    return 0;
}
