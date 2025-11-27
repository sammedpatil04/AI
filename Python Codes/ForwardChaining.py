# Simple Forward Chaining Example

# USER INPUT

# Step 1: Input facts
facts = set(input("Enter initial facts (space-separated): ").split())

# Step 2: Input rules
# Format: IF a b THEN c  -> input as: a b c
n = int(input("Enter number of rules: "))
rules = []
for _ in range(n):
    rule_input = input("Enter rule (IF ... THEN ...): ").split()
    rules.append((set(rule_input[:-1]), rule_input[-1]))  # (conditions, conclusion)

# Step 3: Input goal
goal = input("Enter goal: ")

# Forward Chaining Algorithm
inferred = set()
added = True

while added:
    added = False
    for cond, conclusion in rules:
        if cond.issubset(facts) and conclusion not in facts:
            facts.add(conclusion)
            inferred.add(conclusion)
            print(f"Inferred: {conclusion}")
            added = True
            if conclusion == goal:
                print(f"\nGoal '{goal}' reached!")
                added = False
                break

if goal not in facts:
    print(f"\nGoal '{goal}' cannot be reached.")


'''Enter initial facts (space-separated): A B
Enter number of rules: 3
Enter rule (IF ... THEN ...): A B C
Enter rule (IF ... THEN ...): C D
Enter rule (IF ... THEN ...): B D E
Enter goal: D
'''

'''n = number of rules
m = maximum number of conditions in a rule
| Operation                               | Complexity                                          |
| --------------------------------------- | --------------------------------------------------- |
| Checking a rule’s conditions            | O(m)                                                |
| Forward Chaining (all rules, iterative) | O(n * m * k) where k = number of new facts inferred |
| Worst case                              | O(n² * m) if each rule is checked multiple times    |
| Space                                   | O(n + f) where f = number of facts stored           |
'''