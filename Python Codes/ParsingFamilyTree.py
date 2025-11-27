'''These programs:

Take user input for relations (father/mother).

Build a small knowledge base (KB).

Let user query relationships like:

father of X

mother of X

grandfather of X

grandmother of X'''

# Simple Knowledge Base for Family Tree

father = {}
mother = {}

# --- USER INPUT ---
n = int(input("Enter number of relations: "))

print("\nEnter relations in the form:")
print("father child_name father_name")
print("mother child_name mother_name")

for _ in range(n):
    rel, child, parent = input().split()
    if rel == "father":
        father[child] = parent
    elif rel == "mother":
        mother[child] = parent

# --- QUERY SECTION ---
def get_grandfather(person):
    if person in father and father[person] in father:
        return father[father[person]]
    if person in mother and mother[person] in father:
        return father[mother[person]]
    return "Unknown"

def get_grandmother(person):
    if person in father and father[person] in mother:
        return mother[father[person]]
    if person in mother and mother[person] in mother:
        return mother[mother[person]]
    return "Unknown"

while True:
    print("\nQueries:")
    print("1. father X")
    print("2. mother X")
    print("3. grandfather X")
    print("4. grandmother X")
    print("5. exit")

    choice = input("Enter query: ")

    if choice == "5":
        break

    rel, person = choice.split()

    if rel == "father":
        print("Father of", person, "is:", father.get(person, "Unknown"))
    elif rel == "mother":
        print("Mother of", person, "is:", mother.get(person, "Unknown"))
    elif rel == "grandfather":
        print("Grandfather of", person, "is:", get_grandfather(person))
    elif rel == "grandmother":
        print("Grandmother of", person, "is:", get_grandmother(person))

'''Enter number of relations: 4
father John Robert
mother John Linda
father Mary Charles
mother Mary Susan

Sample Query:

father John
grandmother Mary'''


'''| Operation                | Time Complexity | Space Used   |
| ------------------------ | --------------- | ------------ |
| Parent lookup            | **O(1)**        | O(N)         |
| Child lookup             | **O(1)**        | O(N)         |
| Sibling lookup           | **O(n)**        | O(N)         |
| Ancestor check (DFS/BFS) | **O(N + E)**    | O(N)         |
| Total storage            | —               | **O(N + E)** |
'''