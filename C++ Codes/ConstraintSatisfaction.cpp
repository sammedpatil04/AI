/*CSP: Map Coloring (Australia Map)

Variables: {WA, NT, SA, Q, NSW, V}
Domain: {Red, Green, Blue}
Constraints: Adjacent regions must NOT have the same color.*/

#include <bits/stdc++.h>
using namespace std;

vector<string> variables = {"WA","NT","SA","Q","NSW","V"};

map<string, vector<string>> domains = {
    {"WA", {"Red","Green","Blue"}},
    {"NT", {"Red","Green","Blue"}},
    {"SA", {"Red","Green","Blue"}},
    {"Q",  {"Red","Green","Blue"}},
    {"NSW",{"Red","Green","Blue"}},
    {"V",  {"Red","Green","Blue"}}
};

map<string, vector<string>> neighbors = {
    {"WA", {"NT","SA"}},
    {"NT", {"WA","SA","Q"}},
    {"SA", {"WA","NT","Q","NSW","V"}},
    {"Q",  {"NT","SA","NSW"}},
    {"NSW",{"SA","Q","V"}},
    {"V",  {"SA","NSW"}}
};

bool is_valid(string var, string value, map<string,string> &assign) {
    for (string nb : neighbors[var]) {
        if (assign.count(nb) && assign[nb] == value)
            return false;
    }
    return true;
}

bool backtrack(map<string,string> &assign) {
    if (assign.size() == variables.size())
        return true;

    string var;
    for (string v : variables) 
        if (!assign.count(v)) {
            var = v;
            break;
        }

    for (string value : domains[var]) {
        if (is_valid(var, value, assign)) {
            assign[var] = value;
            if (backtrack(assign)) return true;
            assign.erase(var);
        }
    }
    return false;
}

int main() {
    map<string,string> assignment;

    if (backtrack(assignment)) {
        cout << "Solution:\n";
        for (auto &p : assignment)
            cout << p.first << " = " << p.second << "\n";
    } else {
        cout << "No solution found.\n";
    }
}
