# Tournament Match Management System

A menu-driven **DSA mini project in C** that manages tournament matches using a **Binary Search Tree (Binary Tree)**.
Every match is a node of the tree and the **Match ID** is the key.

| Item | Details |
|------|---------|
| Language | C (C99) |
| Data structure | Binary Tree / Binary Search Tree |
| Concepts | Insertion, Traversals (Inorder, Preorder, Postorder, Level order), Search, Deletion, Recursion, Queue, File Handling, Dynamic Memory |

## Features

- Add (insert) a match into the binary tree (duplicate IDs rejected)
- Enter / update match results
- Search by Match ID (binary search, O(h)) and by team name
- Delete a match (leaf, one child, two children)
- **Four traversals:** Inorder, Preorder, Postorder, Level order
- Points table (Win = 3, Draw = 1, Loss = 0, sorted by points then goal difference)
- Tournament statistics (total, played, pending, tree height, min / max ID)
- Sideways tree-structure display
- Save / load data from file (`matches.dat`, tree shape preserved)
- Input validation and proper memory clean-up (`free`)

## Project Structure

```
tournament-match-management/
├── main.c          # menu, input handling
├── tournament.c    # all binary tree logic
├── tournament.h    # struct + function prototypes
├── Makefile        # build script
├── docs/
│   └── sample_output.txt
├── README.md
├── LICENSE
└── .gitignore
```

## How It Works

```c
typedef struct Match {
    int  matchId;               // BST key
    char teamA[16], teamB[16];
    char date[11], venue[16];
    int  scoreA, scoreB, played;
    struct Match *left;         // smaller Match IDs
    struct Match *right;        // larger Match IDs
} Match;
```

Insertion (recursive): smaller ID goes to the left subtree, larger ID to the right subtree.

Example tree built by the demo data (IDs inserted in this order: 50, 30, 70, 20, 40, 60, 80):

```
              50
            /    \
          30      70
         /  \    /  \
        20  40  60  80
```

| Traversal | Order | Output for the tree above |
|-----------|-------|---------------------------|
| Inorder | Left - Root - Right | 20 30 40 50 60 70 80 (sorted) |
| Preorder | Root - Left - Right | 50 30 20 40 70 60 80 |
| Postorder | Left - Right - Root | 20 40 30 60 80 70 50 |
| Level order | Level by level (queue) | 50 30 70 20 40 60 80 |

## Time Complexity

| Operation | Average | Worst (skewed tree) |
|-----------|---------|---------------------|
| Insert | O(log n) | O(n) |
| Search by ID | O(log n) | O(n) |
| Delete | O(log n) | O(n) |
| Traversals | O(n) | O(n) |
| Search by team | O(n) | O(n) |

## Build and Run

**Linux / macOS / WSL**
```bash
make
./tournament
```

**Without make (any OS with gcc, e.g. MinGW on Windows)**
```bash
gcc -Wall -Wextra -std=c99 -o tournament main.c tournament.c
./tournament        # Windows: tournament.exe
```

**Code::Blocks / Dev-C++ / Turbo-style IDEs:** create a project and add `main.c`, `tournament.c`, `tournament.h`.

Tip: choose option **15 (Load demo data)** to fill the tree instantly and try every traversal.

## Sample Output

See [`docs/sample_output.txt`](docs/sample_output.txt). Tree structure (menu option 12):

```
                [80] India v England
        [70] Brazil v Argentina
                [60] Japan v Korea
[50] India v Australia
                [40] Spain v Italy
        [30] England v Pakistan
                [20] Germany v France
```

## Future Scope

- Self-balancing tree (AVL / Red-Black) to guarantee O(log n)
- Knockout bracket generation (winner moves up the tree)
- Search by date range, GUI / web front-end

## Author

<Your Name> - <Roll No.> - <Class / College>

## License

MIT - see [LICENSE](LICENSE).
