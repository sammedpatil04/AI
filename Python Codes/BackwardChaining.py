# Simple Backward Chaining Example

# ---------------- USER INPUT ----------------
# Step 1: Enter facts
facts = set(input("Enter initial facts (space-separated): ").split())

# Step 2: Enter rules
# Format: IF a b THEN c  -> input as: a b c
n = int(input("Enter number of rules: "))
rules = []
for _ in range(n):
    rule_input = input("Enter rule (IF ... THEN ...): ").split()
    rules.append((set(rule_input[:-1]), rule_input[-1]))  # (conditions, conclusion)

# Step 3: Enter goal
goal = input("Enter goal: ")

# ---------------- BACKWARD CHAINING FUNCTION ----------------
def backward_chaining(goal, facts, rules, visited=set()):
    if goal in facts:
        return True
    if goal in visited:
        return False  # prevent infinite loops
    visited.add(goal)

    for cond, conclusion in rules:
        if conclusion == goal:
            # check if all conditions can be satisfied
            all_true = True
            for c in cond:
                if not backward_chaining(c, facts, rules, visited):
                    all_true = False
                    break
            if all_true:
                facts.add(goal)  # add to facts as proven
                print(f"Goal '{goal}' inferred using rule: {cond} -> {conclusion}")
                return True
    return False

# ---------------- RUN BACKWARD CHAINING ----------------
if backward_chaining(goal, facts, rules):
    print(f"\nGoal '{goal}' can be reached.")
else:
    print(f"\nGoal '{goal}' cannot be reached.")


'''Enter initial facts (space-separated): A B
Enter number of rules: 3
Enter rule (IF ... THEN ...): A B C
Enter rule (IF ... THEN ...): C D
Enter rule (IF ... THEN ...): B D E
Enter goal: D
'''

'''n = number of rules

m = max conditions per rule

| Operation                       | Complexity                         |
| ------------------------------- | ---------------------------------- |
| Checking a single rule          | O(m)                               |
| Worst-case traversal            | O(n * m)                           |
| Recursion depth                 | ≤ number of rules (n)              |
| Space (recursion stack + facts) | O(n + f) where f = number of facts |
'''