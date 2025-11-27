/*#Simulated Annealing for TSP
The algorithm:
Starts with a random path
Generates a new path by swapping two cities
Accepts better solutions always
Accepts worse solutions with a probability depending on temperature'''
*/
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdlib>
using namespace std;

// Distance between two cities
double distXY(pair<double,double> a, pair<double,double> b) {
    return sqrt(pow(a.first - b.first, 2) + pow(a.second - b.second, 2));
}

// Total cost of a tour
double tourCost(vector<int>& tour, vector<pair<double,double>>& cities) {
    double cost = 0;
    int n = tour.size();
    for (int i = 0; i < n; i++) {
        cost += distXY(cities[tour[i]], cities[tour[(i + 1) % n]]);
    }
    return cost;
}

// Simulated Annealing (Heuristic Search)
vector<int> simulatedAnnealing(vector<pair<double,double>>& cities,
                               double temp, double cooling) {
    int n = cities.size();
    vector<int> current(n), best(n);

    // Random initial tour
    for (int i = 0; i < n; i++) current[i] = i;
    random_shuffle(current.begin(), current.end());

    double currentCost = tourCost(current, cities);
    best = current;
    double bestCost = currentCost;

    while (temp > 0.001) {

        // Generate neighbor
        vector<int> next = current;
        int i = rand() % n;
        int j = rand() % n;
        swap(next[i], next[j]);

        double nextCost = tourCost(next, cities);

        // Accept better solution
        if (nextCost < currentCost) {
            current = next;
            currentCost = nextCost;
        }
        else {
            double p = exp((currentCost - nextCost) / temp);
            double r = (double)rand() / RAND_MAX;
            if (r < p) {
                current = next;
                currentCost = nextCost;
            }
        }

        if (currentCost < bestCost) {
            best = current;
            bestCost = currentCost;
        }

        temp *= cooling; // reduce temperature
    }

    return best;
}

int main() {
    int n;
    cout << "Enter number of cities: ";
    cin >> n;

    vector<pair<double,double>> cities(n);
    cout << "Enter coordinates (x y):\n";
    for (int i = 0; i < n; i++)
        cin >> cities[i].first >> cities[i].second;

    double temp, cooling;
    cout << "Enter starting temperature: ";
    cin >> temp;
    cout << "Enter cooling rate (0.8 - 0.999): ";
    cin >> cooling;

    vector<int> best = simulatedAnnealing(cities, temp, cooling);

    cout << "\nBest tour found:\n";
    for (int c : best) cout << c << " ";
    cout << "\nTour cost: " << tourCost(best, cities) << endl;

    return 0;
}




/*Enter number of cities: 4
Enter city coordinates (x y):
0 0
0 5
5 5
5 0
Enter starting temperature: 1000
Enter cooling rate (0.95)
*/

/*| Complexity           | Value          | Notes                                              |
| -------------------- | -------------- | -------------------------------------------------- |
| **Time Complexity**  | (O(k \cdot n)) | *k = number of iterations*, *n = number of cities* |
| **Space Complexity** | (O(n))         | storing current and best tours                     |
*/

/*Why this matches heuristic search technique

Uses evaluation function (tour cost = heuristic).

Uses neighbor generation similar to Hill Climbing.

Uses probabilistic acceptance to escape local optima.

Uses temperature control like traditional Simulated Annealing.*/