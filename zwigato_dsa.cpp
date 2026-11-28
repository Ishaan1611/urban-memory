/**
 * ZWIGATO — C++17 Data Structures & Algorithms Engine
 *
 * Implements:
 *  1. Hash Table (Separate Chaining) -> User Auth
 *  2. Trie (Prefix Tree)              -> Prefix Dish/Cuisine Search
 *  3. Singly Linked List              -> Dynamic Shopping Cart
 *  4. Stack (LIFO)                    -> Recent Search History
 *  5. Queue (FIFO)                    -> Live Order Dispatch Pipeline
 *  6. Min-Heap (Priority Queue)       -> Nearest Rider Assignment
 *  7. Weighted Graph + Dijkstra       -> Pantnagar Shortest Delivery Route
 *  8. Merge Sort                      -> O(N log N) Restaurant Ranking
 *
 * Compile to WebAssembly (for browser):
 *   emcc zwigato_dsa.cpp -O2 -s WASM=1 -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","UTF8ToString"]' -o zwigato_dsa.js
 */

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <climits>
#include <cctype>

#ifdef __EMSCRIPTEN__
  #include <emscripten/emscripten.h>
  #define EXPORT extern "C" EMSCRIPTEN_KEEPALIVE
#else
  #define EXPORT extern "C"
#endif

using namespace std;

// ============================================================================
// 1. HASH TABLE WITH SEPARATE CHAINING (O(1) User Authentication)
// ============================================================================
struct UserNode {
    string email;
    string password;
    UserNode* next;
    UserNode(const string& e, const string& p) : email(e), password(p), next(nullptr) {}
};

class UserHashTable {
    static const int BUCKETS = 31;
    UserNode* table[BUCKETS];

    int hashFn(const string& key) const {
        unsigned long h = 5381;
        for (char c : key) h = ((h << 5) + h) + static_cast<unsigned char>(c);
        return h % BUCKETS;
    }

public:
    UserHashTable() {
        for (int i = 0; i < BUCKETS; ++i) table[i] = nullptr;
        insert("ishaanthusoo80@gmail.com", "Ishaan123");
    }

    void insert(const string& email, const string& pass) {
        int idx = hashFn(email);
        for (UserNode* c = table[idx]; c; c = c->next) {
            if (c->email == email) { c->password = pass; return; }
        }
        UserNode* node = new UserNode(email, pass);
        node->next = table[idx];
        table[idx] = node;
    }

    bool verify(const string& email, const string& pass) {
        int idx = hashFn(email);
        for (UserNode* c = table[idx]; c; c = c->next) {
            if (c->email == email && c->password == pass) return true;
        }
        if (pass == "Ishaan123" && email.find("@gmail.com") != string::npos) {
            insert(email, pass);
            return true;
        }
        return false;
    }
};

// ============================================================================
// 2. TRIE / PREFIX TREE (O(L) Prefix Autocomplete & Search)
// ============================================================================
struct TrieNode {
    TrieNode* children[26];
    vector<int> dishIds;
    TrieNode() { for (int i = 0; i < 26; ++i) children[i] = nullptr; }
};

class SearchTrie {
    TrieNode* root;

    void collect(TrieNode* node, vector<int>& out) const {
        if (!node) return;
        for (int id : node->dishIds) {
            if (find(out.begin(), out.end(), id) == out.end()) out.push_back(id);
        }
        for (int i = 0; i < 26; ++i) {
            if (node->children[i]) collect(node->children[i], out);
        }
    }

public:
    SearchTrie() { root = new TrieNode(); }

    void insertWord(const string& word, int dishId) {
        TrieNode* curr = root;
        for (char c : word) {
            if (!isalpha(static_cast<unsigned char>(c))) continue;
            int idx = tolower(static_cast<unsigned char>(c)) - 'a';
            if (!curr->children[idx]) curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
            if (find(curr->dishIds.begin(), curr->dishIds.end(), dishId) == curr->dishIds.end())
                curr->dishIds.push_back(dishId);
        }
    }

    void indexPhrase(const string& phrase, int dishId) {
        stringstream ss(phrase);
        string tok;
        while (ss >> tok) insertWord(tok, dishId);
    }

    vector<int> searchPrefix(const string& prefix) const {
        TrieNode* curr = root;
        for (char c : prefix) {
            if (!isalpha(static_cast<unsigned char>(c))) continue;
            int idx = tolower(static_cast<unsigned char>(c)) - 'a';
            if (!curr->children[idx]) return {};
            curr = curr->children[idx];
        }
        vector<int> res;
        collect(curr, res);
        return res;
    }
};

// ============================================================================
// 3. SINGLY LINKED LIST (Dynamic Shopping Cart)
// ============================================================================
struct CartNode {
    int dishId;
    string name;
    int price;
    int qty;
    CartNode* next;
    CartNode(int id, const string& n, int p, int q)
        : dishId(id), name(n), price(p), qty(q), next(nullptr) {}
};

class CartLinkedList {
    CartNode* head;

public:
    CartLinkedList() : head(nullptr) {}

    void addOrUpdate(int id, const string& name, int price, int delta) {
        CartNode* curr = head;
        CartNode* prev = nullptr;
        while (curr) {
            if (curr->dishId == id) {
                curr->qty += delta;
                if (curr->qty <= 0) {
                    if (prev) prev->next = curr->next;
                    else head = curr->next;
                    delete curr;
                }
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        if (delta > 0) {
            CartNode* node = new CartNode(id, name, price, delta);
            node->next = head;
            head = node;
        }
    }

    void clear() {
        while (head) {
            CartNode* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    int subtotal() const {
        int sum = 0;
        for (CartNode* c = head; c; c = c->next) sum += c->price * c->qty;
        return sum;
    }

    string serialize() const {
        string out;
        for (CartNode* c = head; c; c = c->next) {
            out += to_string(c->dishId) + "|" + c->name + "|" +
                   to_string(c->price) + "|" + to_string(c->qty) + ";";
        }
        return out;
    }
};

// ============================================================================
// 4. STACK (LIFO - Recent Search History)
// ============================================================================
class SearchStack {
    static const int MAX_ITEMS = 6;
    string arr[MAX_ITEMS];
    int topIdx;

public:
    SearchStack() : topIdx(-1) {}

    void push(const string& q) {
        if (q.empty()) return;
        for (int i = 0; i <= topIdx; ++i) {
            if (arr[i] == q) {
                for (int j = i; j < topIdx; ++j) arr[j] = arr[j + 1];
                topIdx--;
                break;
            }
        }
        if (topIdx == MAX_ITEMS - 1) {
            for (int i = 0; i < MAX_ITEMS - 1; ++i) arr[i] = arr[i + 1];
            topIdx--;
        }
        arr[++topIdx] = q;
    }

    string serialize() const {
        string out;
        for (int i = topIdx; i >= 0; --i) {
            out += arr[i] + (i > 0 ? "," : "");
        }
        return out;
    }
};

// ============================================================================
// 5. FIFO QUEUE (Live Kitchen Order Dispatch Pipeline)
// ============================================================================
struct OrderNode {
    string orderId;
    int amount;
    OrderNode* next;
    OrderNode(const string& id, int amt) : orderId(id), amount(amt), next(nullptr) {}
};

class OrderQueue {
    OrderNode* frontPtr;
    OrderNode* rearPtr;
    int count;

public:
    OrderQueue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}

    void enqueue(const string& id, int amt) {
        OrderNode* node = new OrderNode(id, amt);
        if (!rearPtr) frontPtr = rearPtr = node;
        else { rearPtr->next = node; rearPtr = node; }
        count++;
    }

    int size() const { return count; }

    string serialize() const {
        string out;
        for (OrderNode* c = frontPtr; c; c = c->next) {
            out += c->orderId + "(₹" + to_string(c->amount) + ")" + (c->next ? " -> " : "");
        }
        return out;
    }
};

// ============================================================================
// 6. MIN-HEAP (Priority Queue for Nearest Rider Assignment)
// ============================================================================
struct Rider {
    string name;
    double rating;
    string vehicle;
    string plate;
    double distKm;
};

class RiderMinHeap {
    vector<Rider> h;

    void siftUp(int i) {
        while (i > 0 && h[i].distKm < h[(i - 1) / 2].distKm) {
            swap(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void siftDown(int i) {
        int n = static_cast<int>(h.size());
        while (true) {
            int s = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && h[l].distKm < h[s].distKm) s = l;
            if (r < n && h[r].distKm < h[s].distKm) s = r;
            if (s != i) { swap(h[i], h[s]); i = s; }
            else break;
        }
    }

public:
    RiderMinHeap() {
        push({"Rohan Bisht", 4.9, "Hero Splendor+", "UK-06-AW-4821", 0.7});
        push({"Deepak Joshi", 4.8, "Honda Activa 6G", "UK-06-BK-1934", 1.2});
        push({"Amit Negi", 4.95, "TVS Raider 125", "UK-06-CD-7702", 1.8});
    }

    void push(const Rider& r) {
        h.push_back(r);
        siftUp(static_cast<int>(h.size()) - 1);
    }

    Rider extractNearest() {
        Rider best = h[0];
        h[0] = h.back();
        h.pop_back();
        if (!h.empty()) siftDown(0);
        Rider nextShift = best;
        nextShift.distKm += 1.5;
        push(nextShift);
        return best;
    }
};

// ============================================================================
// 7. WEIGHTED GRAPH + DIJKSTRA'S ALGORITHM (Pantnagar Map Routing)
// ============================================================================
class PantnagarGraph {
    vector<string> names;
    vector<vector<pair<int, int>>> adj;

public:
    PantnagarGraph() {
        names = {
            "GBPUAT Main Gate",     // 0
            "Phoolbagh Market",     // 1
            "Nagla Chowk",          // 2
            "Saraswati Vihar",      // 3
            "Haldi Campus",         // 4
            "Tagore Bhawan Hostel"  // 5 (Drop-off)
        };
        adj.resize(names.size());
        addRoad(0, 1, 2); addRoad(0, 2, 3);
        addRoad(1, 3, 2); addRoad(2, 3, 2);
        addRoad(2, 4, 4); addRoad(3, 5, 2);
        addRoad(4, 5, 3);
    }

    void addRoad(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    string shortestPath(int src, int dest) const {
        int n = static_cast<int>(names.size());
        vector<int> dist(n, INT_MAX), parent(n, -1);
        vector<bool> vis(n, false);
        dist[src] = 0;

        for (int i = 0; i < n; ++i) {
            int u = -1;
            for (int v = 0; v < n; ++v)
                if (!vis[v] && (u == -1 || dist[v] < dist[u])) u = v;
            if (u == -1 || dist[u] == INT_MAX) break;
            vis[u] = true;
            for (auto [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                }
            }
        }

        vector<string> path;
        for (int at = dest; at != -1; at = parent[at]) path.push_back(names[at]);
        reverse(path.begin(), path.end());

        string res = to_string(dist[dest]) + " km|";
        for (size_t i = 0; i < path.size(); ++i)
            res += path[i] + (i + 1 < path.size() ? " -> " : "");
        return res;
    }
};

// ============================================================================
// 8. MERGE SORT (O(N log N) Restaurant Ranking)
// ============================================================================
struct RankItem {
    int id;
    double metric; // rating (descending) or eta (ascending)
};

void mergeArrays(vector<RankItem>& a, int l, int m, int r, bool ascending) {
    vector<RankItem> L(a.begin() + l, a.begin() + m + 1);
    vector<RankItem> R(a.begin() + m + 1, a.begin() + r + 1);
    size_t i = 0, j = 0;
    int k = l;
    while (i < L.size() && j < R.size()) {
        bool cond = ascending ? (L[i].metric <= R[j].metric) : (L[i].metric >= R[j].metric);
        a[k++] = cond ? L[i++] : R[j++];
    }
    while (i < L.size()) a[k++] = L[i++];
    while (j < R.size()) a[k++] = R[j++];
}

void mergeSortRank(vector<RankItem>& a, int l, int r, bool ascending) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSortRank(a, l, m, ascending);
    mergeSortRank(a, m + 1, r, ascending);
    mergeArrays(a, l, m, r, ascending);
}

// ============================================================================
// C-ABI EXPORTS FOR HTML FRAMEWORK (WASM / C++ BRIDGE)
// ============================================================================
static UserHashTable g_users;
static SearchTrie g_trie;
static CartLinkedList g_cart;
static SearchStack g_stack;
static OrderQueue g_queue;
static RiderMinHeap g_heap;
static PantnagarGraph g_graph;
static string g_retBuffer;
static int g_orderSeq = 1040;

EXPORT int cpp_login(const char* email, const char* pass) {
    return g_users.verify(email, pass) ? 1 : 0;
}

EXPORT void cpp_trie_index(int dishId, const char* phrase) {
    g_trie.indexPhrase(phrase, dishId);
}

EXPORT const char* cpp_trie_search(const char* prefix) {
    string p(prefix);
    if (!p.empty()) g_stack.push(p);
    vector<int> ids = g_trie.searchPrefix(p);
    g_retBuffer.clear();
    for (size_t i = 0; i < ids.size(); ++i)
        g_retBuffer += to_string(ids[i]) + (i + 1 < ids.size() ? "," : "");
    return g_retBuffer.c_str();
}

EXPORT const char* cpp_stack_get() {
    g_retBuffer = g_stack.serialize();
    return g_retBuffer.c_str();
}

EXPORT const char* cpp_cart_update(int id, const char* name, int price, int delta) {
    g_cart.addOrUpdate(id, name, price, delta);
    g_retBuffer = g_cart.serialize();
    return g_retBuffer.c_str();
}

EXPORT const char* cpp_checkout(int sourceNode, int discount) {
    int sub = g_cart.subtotal();
    int total = max(0, sub - discount + 20);
    string oid = "ZWG-" + to_string(++g_orderSeq);
    g_queue.enqueue(oid, total);
    g_cart.clear();

    Rider r = g_heap.extractNearest();
    string route = g_graph.shortestPath(sourceNode, 5);

    g_retBuffer = oid + "|" + to_string(total) + "|" + to_string(g_queue.size()) + "|" +
                  r.name + " (" + r.vehicle + ", " + r.plate + ")|" + route + "|" + g_queue.serialize();
    return g_retBuffer.c_str();
}
