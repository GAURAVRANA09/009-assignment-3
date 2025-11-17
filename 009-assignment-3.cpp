#include <bits/stdc++.h>
using namespace std;

// ----------------------
// Building Data ADT
// ----------------------
class Building {
public:
    int id;
    string name;
    string location;

    Building(int id, string name, string loc) {
        this->id = id;
        this->name = name;
        this->location = loc;
    }
};

// ----------------------
// BST IMPLEMENTATION
// ----------------------
class BSTNode {
public:
    Building* data;
    BSTNode *left, *right;

    BSTNode(Building* b) {
        data = b;
        left = right = NULL;
    }
};

class BST {
public:
    BSTNode* root = NULL;

    BSTNode* insert(BSTNode* node, Building* b) {
        if (!node) return new BSTNode(b);
        if (b->id < node->data->id) node->left = insert(node->left, b);
        else node->right = insert(node->right, b);
        return node;
    }

    void insertBuilding(Building* b) {
        root = insert(root, b);
    }

    void inorder(BSTNode* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data->name << " ";
        inorder(node->right);
    }
};

// ----------------------
// AVL IMPLEMENTATION
// ----------------------
class AVLNode {
public:
    Building* data;
    AVLNode *left, *right;
    int height;

    AVLNode(Building* b) {
        data = b;
        left = right = NULL;
        height = 1;
    }
};

class AVL {
public:
    AVLNode* root = NULL;

    int getHeight(AVLNode* n) { return n ? n->height : 0; }

    int getBalance(AVLNode* n) {
        return n ? getHeight(n->left) - getHeight(n->right) : 0;
    }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        y->left = x->right;
        x->right = y;
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        x->right = y->left;
        y->left = x;
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        return y;
    }

    AVLNode* insert(AVLNode* node, Building* b) {
        if (!node) return new AVLNode(b);

        if (b->id < node->data->id)
            node->left = insert(node->left, b);
        else
            node->right = insert(node->right, b);

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        // Rotations
        if (balance > 1 && b->id < node->left->data->id)
            return rightRotate(node);
        if (balance < -1 && b->id > node->right->data->id)
            return leftRotate(node);
        if (balance > 1 && b->id > node->left->data->id) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && b->id < node->right->data->id) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void insertBuilding(Building* b) {
        root = insert(root, b);
    }
};

// ----------------------
// GRAPH IMPLEMENTATION
// ----------------------
class Graph {
public:
    int n;
    vector<vector<pair<int,int>>> adj;

    Graph(int n) {
        this->n = n;
        adj.resize(n);
    }

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    void BFS(int start) {
        vector<bool> visited(n, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        cout << "BFS: ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << u << " ";
            for (auto &p : adj[u]) {
                if (!visited[p.first]) {
                    visited[p.first] = true;
                    q.push(p.first);
                }
            }
        }
        cout << endl;
    }

    void DFSUtil(int u, vector<bool> &visited) {
        visited[u] = true;
        cout << u << " ";
        for (auto &p : adj[u])
            if (!visited[p.first])
                DFSUtil(p.first, visited);
    }

    void DFS(int start) {
        vector<bool> visited(n, false);
        cout << "DFS: ";
        DFSUtil(start, visited);
        cout << endl;
    }
};

// ----------------------
// DIJKSTRA
// ----------------------
void dijkstra(vector<vector<pair<int,int>>> &adj, int src) {
    int n = adj.size();
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();

        for (auto &p : adj[u]) {
            int v = p.first, w = p.second;
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "Dijkstra Distances:\n";
    for (int i = 0; i < n; i++)
        cout << "Node " << i << " : " << dist[i] << endl;
}

// ----------------------
// MAIN
// ----------------------
int main() {

    Building* b1 = new Building(10, "Library", "Block A");
    Building* b2 = new Building(5, "Admin", "Block B");
    Building* b3 = new Building(20, "Labs", "Block C");

    // BST
    BST bst;
    bst.insertBuilding(b1);
    bst.insertBuilding(b2);
    bst.insertBuilding(b3);

    cout << "BST Inorder: ";
    bst.inorder(bst.root);
    cout << endl;

    // AVL
    AVL avl;
    avl.insertBuilding(b1);
    avl.insertBuilding(b2);
    avl.insertBuilding(b3);

    cout << "AVL Tree built successfully.\n";

    // Graph
    Graph g(3);
    g.addEdge(0, 1, 5);
    g.addEdge(1, 2, 7);

    g.BFS(0);
    g.DFS(0);

    // Dijkstra
    dijkstra(g.adj, 0);

    return 0;
}
