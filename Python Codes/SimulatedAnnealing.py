#Simulated Annealing for TSP
'''The algorithm:
Starts with a random path
Generates a new path by swapping two cities
Accepts better solutions always
Accepts worse solutions with a probability depending on temperature'''

import math
import random

# Distance between two cities
def dist(a, b):
    return math.sqrt((a[0] - b[0])**2 + (a[1] - b[1])**2)

# Total cost of a tour
def tour_cost(tour, cities):
    cost = 0
    n = len(tour)
    for i in range(n):
        cost += dist(cities[tour[i]], cities[tour[(i + 1) % n]])
    return cost

# Simulated Annealing (Heuristic Search)
def simulated_annealing(cities, temp, cooling):
    n = len(cities)

    # Start with a random tour
    current = list(range(n))
    random.shuffle(current)
    current_cost = tour_cost(current, cities)

    best = current[:]
    best_cost = current_cost

    while temp > 0.001:
        # Generate a neighbor (swap 2 cities)
        i, j = random.sample(range(n), 2)
        new = current[:]
        new[i], new[j] = new[j], new[i]
        new_cost = tour_cost(new, cities)

        # If better, accept
        if new_cost < current_cost:
            current = new
            current_cost = new_cost
        else:
            # Accept worse with probability e^(-ΔE/T)
            p = math.exp((current_cost - new_cost) / temp)
            if random.random() < p:
                current = new
                current_cost = new_cost

        # Update best solution
        if current_cost < best_cost:
            best = current[:]
            best_cost = current_cost

        temp *= cooling  # reduce temperature

    return best, best_cost


# ---------------- USER INPUT ----------------
n = int(input("Enter number of cities: "))
cities = []

print("Enter coordinates (x y):")
for _ in range(n):
    x, y = map(float, input().split())
    cities.append((x, y))

temp = float(input("Enter starting temperature: "))
cooling = float(input("Enter cooling rate (0.8 - 0.999): "))

best_path, best_cost = simulated_annealing(cities, temp, cooling)

print("\nBest tour found:", best_path)
print("Tour cost:", best_cost)


'''Enter number of cities: 4
Enter city coordinates (x y):
0 0
0 5
5 5
5 0
Enter starting temperature: 1000
Enter cooling rate (0.95)
'''

'''| Complexity           | Value          | Notes                                              |
| -------------------- | -------------- | -------------------------------------------------- |
| **Time Complexity**  | (O(k \cdot n)) | *k = number of iterations*, *n = number of cities* |
| **Space Complexity** | (O(n))         | storing current and best tours                     |
'''

'''Why this matches heuristic search technique

Uses evaluation function (tour cost = heuristic).

Uses neighbor generation similar to Hill Climbing.

Uses probabilistic acceptance to escape local optima.

Uses temperature control like traditional Simulated Annealing.'''