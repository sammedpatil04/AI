# Simple CSP: Map Coloring using Backtracking
'''CSP: Map Coloring (Australia Map)

Variables: {WA, NT, SA, Q, NSW, V}
Domain: {Red, Green, Blue}
Constraints: Adjacent regions must NOT have the same color.'''


# Variables and domains
variables = ["WA", "NT", "SA", "Q", "NSW", "V"]
domains = {
    "WA": ["Red", "Green", "Blue"],
    "NT": ["Red", "Green", "Blue"],
    "SA": ["Red", "Green", "Blue"],
    "Q":  ["Red", "Green", "Blue"],
    "NSW":["Red", "Green", "Blue"],
    "V":  ["Red", "Green", "Blue"]
}

# Adjacency (constraints)
neighbors = {
    "WA": ["NT", "SA"],
    "NT": ["WA", "SA", "Q"],
    "SA": ["WA", "NT", "Q", "NSW", "V"],
    "Q":  ["NT", "SA", "NSW"],
    "NSW":["SA", "Q", "V"],
    "V":  ["SA", "NSW"]
}

# Check consistency
def is_valid(var, value, assignment):
    for neighbor in neighbors[var]:
        if neighbor in assignment and assignment[neighbor] == value:
            return False
    return True

# Backtracking CSP solver
def csp_backtrack(assignment):
    if len(assignment) == len(variables):
        return assignment

    var = [v for v in variables if v not in assignment][0]

    for value in domains[var]:
        if is_valid(var, value, assignment):
            assignment[var] = value
            result = csp_backtrack(assignment)
            if result:
                return result
            del assignment[var]
    return None

# MAIN
solution = csp_backtrack({})
print("Solution:")
print(solution)


'''Time Complexity:

For a CSP solved using plain backtracking, if

n = number of variables

d = domain size

Then:

Time Complexity = O(d^n)
Because in the worst case, the algorithm tries all combinations of assignments.

Space Complexity:
Space Complexity = O(n)'''