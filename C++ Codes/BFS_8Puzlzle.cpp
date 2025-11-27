#include <bits/stdc++.h>
using namespace std;

string toString(vector<vector<int>> &b){
    string s="";
    for(auto &r:b) for(int x:r) s+=to_string(x);
    return s;
}

// Generate neighbors
vector<string> getNeighbors(string s){
    vector<vector<int>> moves={
        {1,3},{0,2,4},{1,5},
        {0,4,6},{1,3,5,7},{2,4,8},
        {3,7},{4,6,8},{5,7}
    };

    int zero = s.find('0');
    vector<string> res;

    for(int m : moves[zero]){
        string t = s;
        swap(t[zero], t[m]);
        res.push_back(t);
    }
    return res;
}

// BFS
unordered_map<string,string> bfs(string start, string goal="123456780"){
    queue<string> q;
    unordered_set<string> vis;
    unordered_map<string,string> parent;

    q.push(start);
    vis.insert(start);
    parent[start]="";

    while(!q.empty()){
        string cur = q.front(); q.pop();

        if(cur == goal) return parent;

        for(string nxt : getNeighbors(cur)){
            if(!vis.count(nxt)){
                vis.insert(nxt);
                parent[nxt] = cur;
                q.push(nxt);
            }
        }
    }
    return {};
}

// Build solution path
vector<string> getPath(unordered_map<string,string> &parent, string goal){
    vector<string> path;
    while(goal != ""){
        path.push_back(goal);
        goal = parent[goal];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main(){
    vector<vector<int>> board(3, vector<int>(3));
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            cin >> board[i][j];

    string start = toString(board);
    auto parent = bfs(start);

    if(parent.empty()){
        cout << "No solution";
    } else {
        auto path = getPath(parent, "123456780");
        cout << "\nSolution Path:\n";
        for(string p : path){
            cout << p.substr(0,3) << "\n"
                 << p.substr(3,3) << "\n"
                 << p.substr(6,3) << "\n\n";
        }
    }
}
