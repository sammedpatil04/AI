'''A* selects the next node using:
f(n) = g(n) + h(n)'''

import heapq

def astar(graph, heuristic, start, goal):
    pq = []  # priority queue
    heapq.heappush(pq, (0, start))
    
    g = {node: float('inf') for node in graph}
    g[start] = 0
    
    parent = {start: None}
    
    while pq:
        f, current = heapq.heappop(pq)

        if current == goal:
            return parent
        
        for neighbor, cost in graph[current]:
            new_g = g[current] + cost

            if new_g < g[neighbor]:
                g[neighbor] = new_g
                f = new_g + heuristic[neighbor]
                parent[neighbor] = current
                heapq.heappush(pq, (f, neighbor))

    return None

def build_path(parent, goal):
    path = []
    while goal:
        path.append(goal)
        goal = parent[goal]
    return path[::-1]

# USER INPUT
n = int(input("Enter number of nodes: "))
graph = {}

print("Enter node names:")
nodes = input().split()

for node in nodes:
    graph[node] = []

e = int(input("Enter number of edges: "))
print("Enter edges (u v cost):")
for _ in range(e):
    u, v, c = input().split()
    c = int(c)
    graph[u].append((v, c))

heuristic = {}
print("Enter heuristic for each node:")
for node in nodes:
    heuristic[node] = int(input(f"h({node}) = "))

start = input("Enter start node: ")
goal = input("Enter goal node: ")

parent = astar(graph, heuristic, start, goal)

if parent:
    path = build_path(parent, goal)
    print("A* Path:", " -> ".join(path))
else:
    print("No path found.")


'''Enter number of nodes: 5
Enter node names:
A B C D E
Enter number of edges: 6
A B 1
A C 4
B D 2
C D 1
D E 3
B E 7
Enter heuristic:
h(A)=7
h(B)=6
h(C)=4
h(D)=2
h(E)=0
Start: A
Goal: E


Time Complexity
Worst Case
Time=O(b^d)
b = branching factor
d = depth of optimal solution


Best Case
Time=O(d)

Space Complexity
Worst Case
Space=O(b^d)'''