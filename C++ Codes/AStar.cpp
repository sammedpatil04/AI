/*
A* selects the next node using:
f(n) = g(n) + h(n)*/


#include <bits/stdc++.h>
using namespace std;

struct Node {
    string name;
    int f;
    bool operator<(const Node &other) const {
        return f > other.f;  // min-heap
    }
};

vector<string> buildPath(map<string,string> &parent, string goal) {
    vector<string> path;
    while (goal != "") {
        path.push_back(goal);
        goal = parent[goal];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter node names:\n";
    vector<string> nodes(n);
    for (int i = 0; i < n; i++) cin >> nodes[i];

    map<string, vector<pair<string,int>>> graph;

    for (auto &node : nodes)
        graph[node] = {};

    int e;
    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges (u v cost):\n";
    for (int i = 0; i < e; i++) {
        string u, v;
        int c;
        cin >> u >> v >> c;
        graph[u].push_back({v, c});
    }

    map<string,int> heuristic;
    cout << "Enter heuristic for each node:\n";
    for (auto &node : nodes) {
        cout << "h(" << node << ") = ";
        cin >> heuristic[node];
    }

    string start, goal;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter goal node: ";
    cin >> goal;

    // A* setup
    priority_queue<Node> pq;
    pq.push({start, 0});

    map<string,int> g;
    for (auto &node : nodes) g[node] = INT_MAX;
    g[start] = 0;

    map<string,string> parent;
    parent[start] = "";

    while (!pq.empty()) {
        auto current = pq.top(); 
        pq.pop();
        string u = current.name;

        if (u == goal) break;

        for (auto &edge : graph[u]) {
            string v = edge.first;
            int cost = edge.second;

            int new_g = g[u] + cost;

            if (new_g < g[v]) {
                g[v] = new_g;
                int f = g[v] + heuristic[v];
                parent[v] = u;
                pq.push({v, f});
            }
        }
    }

    if (!parent.count(goal)) {
        cout << "No path found.\n";
    } else {
        auto path = buildPath(parent, goal);
        cout << "A* Path: ";
        for (auto &p : path) cout << p << " ";
        cout << "\n";
    }
}


/*Enter number of nodes: 5
Enter node names:
A B C D E
Enter number of edges: 6
A B 1
A C 4
B D 2
C D 1
D E 3
B E 7
Enter heuristic:
h(A)=7
h(B)=6
h(C)=4
h(D)=2
h(E)=0
Start: A
Goal: E


Time Complexity
Worst Case
Time=O(b^d)
b = branching factor
d = depth of optimal solution


Best Case
Time=O(d)

Space Complexity
Worst Case
Space=O(b^d)*/