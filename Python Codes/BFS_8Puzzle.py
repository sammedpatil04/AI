from collections import deque

# Convert 2D list to string
def to_string(board):
    return ''.join(str(x) for row in board for x in row)

# Generate next states by moving blank (0)
def get_neighbors(state):
    moves = {
        0:[1,3], 1:[0,2,4], 2:[1,5],
        3:[0,4,6], 4:[1,3,5,7], 5:[2,4,8],
        6:[3,7], 7:[4,6,8], 8:[5,7]
    }
    zero = state.index('0')
    result = []

    for m in moves[zero]:
        s = list(state)
        s[zero], s[m] = s[m], s[zero]
        result.append(''.join(s))

    return result

# BFS
def bfs(start, goal="123456780"):
    q = deque([start])
    visited = {start}
    parent = {start: None}

    while q:
        cur = q.popleft()

        if cur == goal:
            return parent

        for nxt in get_neighbors(cur):
            if nxt not in visited:
                visited.add(nxt)
                parent[nxt] = cur
                q.append(nxt)

    return None

# Build path
def get_path(parent, goal):
    path = []
    while goal:
        path.append(goal)
        goal = parent[goal]
    return path[::-1]

# MAIN
board = [list(map(int, input().split())) for _ in range(3)]
start = to_string(board)

parent = bfs(start)

if parent is None:
    print("No solution")
else:
    print("\nSolution Path:")
    for p in get_path(parent, "123456780"):
        print(p[0:3], p[3:6], p[6:9], "\n")


'''/*
Time Complexity = O(b^d)
where
b = branching factor (average possible moves ≈ 2–4, usually taken as 3)
d = depth of the solution (number of moves to reach goal, average ≈ 20–25)
So for 8-puzzle:
Time Complexity ≈ O(3^d)*/'''