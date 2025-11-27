/*These programs:

Take user input for relations (father/mother).

Build a small knowledge base (KB).

Let user query relationships like:

father of X

mother of X

grandfather of X

grandmother of X*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

map<string, string> father;
map<string, string> mother;

// Functions to find grandparents
string getGrandfather(string p) {
    if (father.count(p) && father.count(father[p]))
        return father[father[p]];
    if (mother.count(p) && father.count(mother[p]))
        return father[mother[p]];
    return "Unknown";
}

string getGrandmother(string p) {
    if (father.count(p) && mother.count(father[p]))
        return mother[father[p]];
    if (mother.count(p) && mother.count(mother[p]))
        return mother[mother[p]];
    return "Unknown";
}

int main() {
    int n;
    cout << "Enter number of relations: ";
    cin >> n;

    cout << "\nEnter relations:\n";
    cout << "father child parent\n";
    cout << "mother child parent\n";

    string rel, child, parent;

    for (int i = 0; i < n; i++) {
        cin >> rel >> child >> parent;
        if (rel == "father") father[child] = parent;
        else if (rel == "mother") mother[child] = parent;
    }

    while (true) {
        cout << "\nQueries:\n";
        cout << "1. father X\n";
        cout << "2. mother X\n";
        cout << "3. grandfather X\n";
        cout << "4. grandmother X\n";
        cout << "5. exit\n";

        string q;
        cout << "Enter query: ";
        cin >> q;

        if (q == "5") break;

        string person;
        cin >> person;

        if (q == "father")
            cout << "Father of " << person << ": " << father[person] << endl;

        else if (q == "mother")
            cout << "Mother of " << person << ": " << mother[person] << endl;

        else if (q == "grandfather")
            cout << "Grandfather of " << person << ": " << getGrandfather(person) << endl;

        else if (q == "grandmother")
            cout << "Grandmother of " << person << ": " << getGrandmother(person) << endl;
    }

    return 0;
}

/*Enter number of relations: 4
father John Robert
mother John Linda
father Mary Charles
mother Mary Susan

Sample Query:

father John
grandmother Mary*/

/*| Operation                | Time Complexity | Space Used   |
| ------------------------ | --------------- | ------------ |
| Parent lookup            | **O(1)**        | O(N)         |
| Child lookup             | **O(1)**        | O(N)         |
| Sibling lookup           | **O(n)**        | O(N)         |
| Ancestor check (DFS/BFS) | **O(N + E)**    | O(N)         |
| Total storage            | —               | **O(N + E)** |
*/