#include <bits/stdc++.h>
using namespace std;

int main() {
    set<string> facts;
    int n;

    cout << "Enter initial facts (space-separated, end with done): ";
    string s;
    while (cin >> s && s != "done") {
        facts.insert(s);
    }

    cout << "Enter number of rules: ";
    cin >> n;
    vector<pair<set<string>, string>> rules;

    cout << "Enter rules (IF a b THEN c) as: a b c\n";
    for (int i = 0; i < n; i++) {
        int m;
        cin >> ws;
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

    set<string> inferred;
    bool added = true;

    while (added) {
        added = false;
        for (auto &r : rules) {
            auto &cond = r.first;
            auto &conclusion = r.second;
            bool all_present = true;
            for (auto &c : cond)
                if (facts.find(c) == facts.end()) all_present = false;

            if (all_present && facts.find(conclusion) == facts.end()) {
                facts.insert(conclusion);
                inferred.insert(conclusion);
                cout << "Inferred: " << conclusion << endl;
                added = true;
                if (conclusion == goal) {
                    cout << "\nGoal '" << goal << "' reached!" << endl;
                    added = false;
                    break;
                }
            }
        }
    }

    if (facts.find(goal) == facts.end())
        cout << "\nGoal '" << goal << "' cannot be reached." << endl;

    return 0;
}

/*Initial facts: A B done
Number of rules: 3
Rules:
A B C
C D
B D E
Goal: D
*/

/*Python input style
Enter initial facts (space-separated): A B
Enter number of rules: 3
Enter rule (IF ... THEN ...): A B C
Enter rule (IF ... THEN ...): C D
Enter rule (IF ... THEN ...): B D E
Enter goal: D
*/

/*n = number of rules
m = maximum number of conditions in a rule
| Operation                               | Complexity                                          |
| --------------------------------------- | --------------------------------------------------- |
| Checking a rule’s conditions            | O(m)                                                |
| Forward Chaining (all rules, iterative) | O(n * m * k) where k = number of new facts inferred |
| Worst case                              | O(n² * m) if each rule is checked multiple times    |
| Space                                   | O(n + f) where f = number of facts stored           |
*/