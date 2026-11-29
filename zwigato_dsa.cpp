#include <iostream>
#include <string>
#include <unordered_map>
#include <cctype>

struct AuthTrieNode {
    std::unordered_map<char, AuthTrieNode*> children;
    bool isEndOfEmail = false;
    std::string password;
};

class AuthTrie {
private:
    AuthTrieNode* root;

    static std::string normalizeEmail(const std::string& raw) {
        std::string out;
        out.reserve(raw.size());
        for (char c : raw) {
            unsigned char uc = static_cast<unsigned char>(c);
            if (!std::isspace(uc)) {
                out.push_back(static_cast<char>(std::tolower(uc)));
            }
        }
        return out;
    }

    AuthTrieNode* findNode(const std::string& email) const {
        std::string key = normalizeEmail(email);
        if (key.empty()) return nullptr;

        AuthTrieNode* curr = root;
        for (char ch : key) {
            auto it = curr->children.find(ch);
            if (it == curr->children.end()) {
                return nullptr;
            }
            curr = it->second;
        }
        return curr;
    }

    void freeTree(AuthTrieNode* node) {
        if (!node) return;
        for (auto& kv : node->children) {
            freeTree(kv.second);
        }
        delete node;
    }

public:
    AuthTrie() {
        root = new AuthTrieNode();
        registerUser("ishaanthusoo80@gmail.com", "Ishaan123");
    }

    ~AuthTrie() {
        freeTree(root);
    }

    // Registers a new user or updates password if email already exists -> O(M)
    bool registerUser(const std::string& email, const std::string& password) {
        std::string key = normalizeEmail(email);
        if (key.find('@') == std::string::npos || password.empty()) {
            return false;
        }

        AuthTrieNode* curr = root;
        for (char ch : key) {
            if (curr->children.find(ch) == curr->children.end()) {
                curr->children[ch] = new AuthTrieNode();
            }
            curr = curr->children[ch];
        }
        curr->isEndOfEmail = true;
        curr->password = password;
        return true;
    }

    // Verifies exact email + password match at terminal Trie node -> O(M)
    bool authenticate(const std::string& email, const std::string& password) const {
        AuthTrieNode* node = findNode(email);
        if (!node || !node->isEndOfEmail) {
            return false;
        }
        return node->password == password;
    }

    // Checks if any registered email starts with a given prefix -> O(P)
    bool hasEmailPrefix(const std::string& prefix) const {
        return findNode(prefix) != nullptr;
    }
};
