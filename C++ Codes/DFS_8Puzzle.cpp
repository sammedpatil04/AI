#include <bits/stdc++.h>
using namespace std;

int LIMIT = 20;   // depth limit

string toString(vector<vector<int>> &b) {
    string s = "";
    for (auto &r : b)
        for (int x : r)
            s += to_string(x);
    return s;
}

vector<string> getNeighbors(string s) {
    vector<vector<int>> moves = {
        {1,3},{0,2,4},{1,5},
        {0,4,6},{1,3,5,7},{2,4,8},
        {3,7},{4,6,8},{5,7}
    };

    int zero = s.find('0');
    vector<string> res;

    for (int m : moves[zero]) {
        string t = s;
        swap(t[zero], t[m]);
        res.push_back(t);
    }
    return res;
}

bool dfs(string state, string goal, int depth,
         unordered_set<string> &vis,
         unordered_map<string,string> &parent)
{
    if (state == goal) return true;
    if (depth == LIMIT) return false;

    for (string nxt : getNeighbors(state)) {
        if (!vis.count(nxt)) {
            vis.insert(nxt);
            parent[nxt] = state;
            if (dfs(nxt, goal, depth+1, vis, parent))
                return true;
        }
    }
    return false;
}

vector<string> buildPath(unordered_map<string,string> &parent,
                         string goal)
{
    vector<string> path;
    while (goal != "") {
        path.push_back(goal);
        goal = parent[goal];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    vector<vector<int>> board(3, vector<int>(3));
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            cin >> board[i][j];

    string start = toString(board);
    string goal = "123456780";

    unordered_set<string> vis;
    vis.insert(start);

    unordered_map<string,string> parent;
    parent[start] = "";

    if (dfs(start, goal, 0, vis, parent)) {
        auto path = buildPath(parent, goal);
        cout << "\nDFS Solution Path:\n";
        for (string p : path) {
            cout << p.substr(0,3) << "\n"
                 << p.substr(3,3) << "\n"
                 << p.substr(6,3) << "\n\n";
        }
    } else {
        cout << "Goal not found within depth limit.";
    }
}

/*Time Complexity = O(b^d)
Space Complexity = O(b*d)
b=3*/