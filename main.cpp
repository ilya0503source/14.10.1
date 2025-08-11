#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEndOfWord = false;
};

class Trie {
private:
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word) {
        TrieNode* current = root;
        for (char c : word) {
            if (current->children.find(c) == current->children.end()) {
                current->children[c] = new TrieNode();
            }
            current = current->children[c];
        }
        current->isEndOfWord = true;
    }

    vector<string> search(const string& prefix) const {
        vector<string> results;
        TrieNode* current = root;

        for (char c : prefix) {
            if (current->children.find(c) == current->children.end()) {
                return results;
            }
            current = current->children[c];
        }

        findWordsFromNode(current, prefix, results);
        return results;
    }

private:
    void findWordsFromNode(TrieNode* node, const string& currentPrefix, vector<string>& results) const {
        if (node->isEndOfWord) {
            results.push_back(currentPrefix);
        }

        for (auto& pair : node->children) {
            string newPrefix = currentPrefix + pair.first;
            findWordsFromNode(pair.second, newPrefix, results);
        }
    }
};

int main() {
    setlocale(LC_ALL, "");
    Trie trie;

    vector<string> dictionary = { "apple", "application", "app", "banana", "bat", "ball" };
    for (const string& word : dictionary) {
        trie.insert(word);
    }

    string input;
    cout << "Введите часть слова (или 'exit' для выхода): ";

    while (true) {
        cin >> input;
        if (input == "exit") break;

        vector<string> suggestions = trie.search(input);

        if (suggestions.empty()) {
            cout << "Нет подходящих слов\n";
        }
        else {
            cout << "Возможные варианты:\n";
            for (const string& word : suggestions) {
                cout << word << "\n";
            }
        }

        cout << "Введите часть слова: ";
    }

    return 0;
}
