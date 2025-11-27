'''Below is a very simple Hill Climbing algorithm for TSP written in Python and C++, with user input, exactly in the style used for heuristic search technique.

Hill Climbing idea for TSP:
Start with a random tour.
Generate a neighbor (swap 2 cities).
If the neighbor is better, move to it.
Stop when no better neighbor is found.'''

import math
import random

# Distance between two cities
def distance(a, b):
    return math.sqrt((a[0] - b[0])**2 + (a[1] - b[1])**2)

# Total route cost
def path_cost(path, cities):
    cost = 0
    for i in range(len(path)):
        cost += distance(cities[path[i]], cities[path[(i+1) % len(path)]])
    return cost

# Hill Climbing for TSP
def hill_climbing(cities):
    n = len(cities)

    # Start with a random path
    current = list(range(n))
    random.shuffle(current)
    current_cost = path_cost(current, cities)

    improved = True

    while improved:
        improved = False
        # Try all neighbors formed by swapping 2 cities
        for i in range(n):
            for j in range(i+1, n):
                new_path = current[:]
                new_path[i], new_path[j] = new_path[j], new_path[i]
                new_cost = path_cost(new_path, cities)

                # Move to better neighbor
                if new_cost < current_cost:
                    current = new_path
                    current_cost = new_cost
                    improved = True
                    break
            if improved:
                break

    return current, current_cost


# ---------------- USER INPUT ------------------
n = int(input("Enter number of cities: "))
cities = []

print("Enter city coordinates (x y):")
for _ in range(n):
    x, y = map(float, input().split())
    cities.append((x, y))

best_path, best_cost = hill_climbing(cities)

print("\nBest path found:", best_path)
print("Path cost:", best_cost)


'''Enter number of cities: 4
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
'''