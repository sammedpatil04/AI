# DFS for 8-puzzle with depth limit

LIMIT = 20   # you can change this depth limit

def to_string(board):
    return ''.join(str(x) for row in board for x in row)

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

# DFS recursive function
def dfs(state, goal, depth, visited, parent):
    if state == goal:
        return True
    if depth == LIMIT:
        return False

    for nxt in get_neighbors(state):
        if nxt not in visited:
            visited.add(nxt)
            parent[nxt] = state
            if dfs(nxt, goal, depth+1, visited, parent):
                return True
    return False

def build_path(parent, goal):
    path = []
    while goal:
        path.append(goal)
        goal = parent[goal]
    return path[::-1]

# MAIN
board = [list(map(int, input().split())) for _ in range(3)]
start = to_string(board)
goal = "123456780"

visited = {start}
parent = {start: None}

if dfs(start, goal, 0, visited, parent):
    path = build_path(parent, goal)
    print("\nDFS Solution Path:")
    for p in path:
        print(p[0:3], p[3:6], p[6:9], "\n")
else:
    print("Goal not found within depth limit.")


'''Time Complexity = O(b^d)
Space Complexity = O(b*d)
b=3'''