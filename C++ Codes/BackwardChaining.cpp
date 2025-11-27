#include <bits/stdc++.h>
using namespace std;

struct Rule {
    set<string> conditions;
    string conclusion;
};

bool backward_chaining(string goal, set<string>& facts, vector<Rule>& rules, set<string>& visited) {
    if (facts.find(goal) != facts.end()) return true;
    if (visited.find(goal) != visited.end()) return false;
    visited.insert(goal);

    for (auto& r : rules) {
        if (r.conclusion == goal) {
            bool all_true = true;
            for (auto &c : r.conditions) {
                if (!backward_chaining(c, facts, rules, visited)) {
                    all_true = false;
                    break;
                }
            }
            if (all_true) {
                facts.insert(goal);
                cout << "Goal '" << goal << "' inferred using rule: ";
                for (auto &c : r.conditions) cout << c << " ";
                cout << "-> " << r.conclusion << endl;
                return true;
            }
        }
    }
    return false;
}

int main() {
    set<string> facts;
    cout << "Enter initial facts (space-separated, end with done): ";
    string s;
    while (cin >> s && s != "done") facts.insert(s);

    int n;
    cout << "Enter number of rules: ";
    cin >> n;
    vector<Rule> rules;

    cout << "Enter rules (IF ... THEN ...) as: a b c" << endl;
    cin.ignore();
    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);
        stringstream ss(line);
        vector<string> tokens;
        string token;
        while (ss >> token) tokens.push_back(token);
        set<string> cond(tokens.begin(), tokens.end() - 1);
        string conclusion = tokens.back();
        rules.push_back({cond, conclusion});
    }

    cout << "Enter goal: ";
    string goal;
    cin >> goal;

    set<string> visited;
    if (backward_chaining(goal, facts, rules, visited))
        cout << "\nGoal '" << goal << "' can be reached." << endl;
    else
        cout << "\nGoal '" << goal << "' cannot be reached." << endl;

    return 0;
}


/*Enter initial facts: A B
Number of rules: 3
Rules:
A B C
C D
B D E
Goal: D
*/

/*n = number of rules

m = max conditions per rule

| Operation                       | Complexity                         |
| ------------------------------- | ---------------------------------- |
| Checking a single rule          | O(m)                               |
| Worst-case traversal            | O(n * m)                           |
| Recursion depth                 | ≤ number of rules (n)              |
| Space (recursion stack + facts) | O(n + f) where f = number of facts |*/