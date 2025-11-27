/*Below is a very simple Hill Climbing algorithm for TSP written in Python and C++, with user input, exactly in the style used for heuristic search technique.

Hill Climbing idea for TSP:

Start with a random tour.

Generate a neighbor (swap 2 cities).

If the neighbor is better, move to it.

Stop when no better neighbor is found.*/


#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

// Distance between two points
double distanceXY(pair<double,double> a, pair<double,double> b) {
    return sqrt(pow(a.first - b.first, 2) + pow(a.second - b.second, 2));
}

// Compute total cost of path
double pathCost(vector<int>& path, vector<pair<double,double>>& cities) {
    double cost = 0;
    int n = path.size();
    for (int i = 0; i < n; i++) {
        cost += distanceXY(cities[path[i]], cities[path[(i + 1) % n]]);
    }
    return cost;
}

// Hill Climbing for TSP
vector<int> hillClimbing(vector<pair<double,double>>& cities) {
    int n = cities.size();
    vector<int> current(n);

    // Random initial path
    for (int i = 0; i < n; i++) current[i] = i;
    random_shuffle(current.begin(), current.end());

    double currentCost = pathCost(current, cities);

    bool improved = true;

    while (improved) {
        improved = false;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                vector<int> newPath = current;
                swap(newPath[i], newPath[j]);
                double newCost = pathCost(newPath, cities);

                if (newCost < currentCost) {
                    current = newPath;
                    currentCost = newCost;
                    improved = true;
                    break;
                }
            }
            if (improved) break;
        }
    }
    return current;
}

int main() {
    int n;
    cout << "Enter number of cities: ";
    cin >> n;

    vector<pair<double,double>> cities(n);
    cout << "Enter coordinates (x y):\n";
    for (int i = 0; i < n; i++) {
        cin >> cities[i].first >> cities[i].second;
    }

    vector<int> best = hillClimbing(cities);

    cout << "\nBest path found:\n";
    for (int x : best) cout << x << " ";
    cout << "\nCost = " << pathCost(best, cities) << endl;

    return 0;
}


/*Enter number of cities: 4
Enter city coordinates (x y):
0 0
0 5
5 5
5 0


| Complexity | Value                                          |
| ---------- | ---------------------------------------------- |
| Time       | **O(n²)** per iteration (swapping pairs)       |
| Total      | **O(k × n²)** where k = number of improvements |
| Space      | **O(n)**                                       |
*/