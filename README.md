# 🌳 RED - BLACK TREE Implementation in C

A menu-driven C program that implements a **Red-Black Tree** — a self-balancing Binary Search Tree. Every insertion and deletion restores the red-black properties through recoloring and rotations, keeping the tree height at **O(log n)**.

---

## 📋 Table of Contents

- ✨ Features
- 📁 Project Structure
- ⚙️ How It Works
- 🛠️ Build & Run
- 📖 Usage
- 🖥️ Sample Output
- 🧩 Edge Cases Handled
- 👤 Author
- 📬 Contact

---

## ✨ Features

- ✅ **Insert** — Insert a key and automatically rebalance via recoloring & rotations
- ✅ **Delete** — Delete a key and restore red-black properties (including double-black fix-up)
- ✅ **Search** — Look up a key in O(log n)
- ✅ **Find Minimum** — Retrieve the leftmost (smallest) node
- ✅ **Delete Minimum** — Remove the smallest key
- ✅ **Find Maximum** — Retrieve the rightmost (largest) node
- ✅ **Delete Maximum** — Remove the largest key
- ✅ **Display BST** — In-order traversal showing each node's color
- ✅ **Interactive Menu** — User-friendly menu with exit confirmation
- ✅ **Duplicate Handling** — Duplicate inserts are rejected gracefully
- ✅ **Memory Management** — Nodes are freed on deletion and on duplicate insertion

---

## 📁 Project Structure

red-black-tree/
|
|-- main.c        # Menu loop, user input, calls tree operations
|-- fun.c         # Core RB-tree logic (insert, delete, rotations, fixups)
|-- main.h        # Tree_t struct, color macros, function prototypes
|-- Makefile      # Build rules
|-- README.md     # This file


### 📄 File Responsibilities

| File | Description |
|------|-------------|
| main.h | Defines Tree_t struct, RED/BLACK macros, SUCCESS/FAILURE, and all function prototypes |
| main.c | Interactive menu-driven driver program |
| fun.c | Implementation of all tree operations: insert_BST, insert_fix, delete_BST, delete_fix, rotate_left, rotate_right, transplant, find_minimum, find_max, search_BST, display_tree |

---

## ⚙️ How It Works

A **Red-Black Tree** maintains five properties:

1. Every node is either 🔴 RED or ⚫ BLACK
2. The root is always ⚫ BLACK
3. Every leaf (NULL) is ⚫ BLACK
4. If a node is 🔴 RED, both its children are ⚫ BLACK (no two consecutive reds)
5. For every node, all simple paths from it to descendant leaves contain the same number of ⚫ black nodes

### 🎨 Node Colors
- 🔴 RED  -> 0
- ⚫ BLACK -> 1

### 🔧 Insertion Fix-up (insert_fix)
After inserting a new 🔴 RED node:
- If parent is 🔴 RED, inspect the uncle:
  - Uncle is 🔴 RED -> Recolor parent, uncle, and grandparent; move up
  - Uncle is ⚫ BLACK -> Perform rotations and recolor to restore balance

### 🧹 Deletion Fix-up (delete_fix)
After deleting a ⚫ BLACK node, a "double-black" situation is resolved by:
- Checking the sibling's color
- Performing appropriate rotations and recoloring
- Propagating the fix-up upward if needed

---

## 🛠️ Build & Run

### 📌 Prerequisites
- GCC compiler
- Make utility

### 🔨 Compile

    make

This compiles main.c and fun.c, then links to a.out.

### ▶️ Run

    ./a.out

### 🧽 Clean

    make clean

Removes object files and a.out.

### 📝 Makefile Reference

    ./a.out: main.o fun.o
        gcc main.o fun.o

    main.o: main.c
        gcc -c main.c

    fun.o: fun.c
        gcc -c fun.c

---

## 📖 Usage

After running ./a.out, you will see the following menu:

    ===========================================     RED BLACK TREE      =====================================

    1. Insert
    2. Delet
    3. Search
    4. Find Minimum
    5. Delete Minimum
    6. Find Maximum
    7. Delete Maximum
    8. Display BST
    9. Exit
    ----------
    Enter the Choise :

### 🎮 Menu Options

| Option | Action | Description |
|--------|--------|-------------|
| 1 | Insert | Insert a new key and rebalance; prompts for multiple inserts |
| 2 | Delete | Delete a key and rebalance |
| 3 | Search | Look up a key |
| 4 | Find Minimum | Display the leftmost node |
| 5 | Delete Minimum | Remove the smallest key |
| 6 | Find Maximum | Display the rightmost node |
| 7 | Delete Maximum | Remove the largest key |
| 8 | Display BST | In-order traversal with node colors |
| 9 | Exit | Confirm and quit |

---

## 🖥️ Sample Output

    $ ./a.out

    ===========================================     RED BLACK TREE      =====================================

    1. Insert
    2. Delet
    3. Search
    4. Find Minimum
    5. Delete Minimum
    6. Find Maximum
    7. Delete Maximum
    8. Display BST
    9. Exit
    ----------
    Enter the Choise : 1

    Enter the element : 10
    Tree before Balancing :
    (10)--(Red->0)

    Tree after insert & balance:
    (10)--(Black->1)

    Do u want to Continue(y/n) : y

    Enter the element : 20
    Tree before Balancing :
    (10)--(Black->1) (20)--(Red->0)

    Tree after insert & balance:
    (10)--(Black->1) (20)--(Red->0)

    Do u want to Continue(y/n) : y

    Enter the element : 30
    Tree before Balancing :
    (10)--(Black->1) (20)--(Red->0) (30)--(Red->0)

    Tree after insert & balance:
    (10)--(Red->0) (20)--(Black->1) (30)--(Red->0)

    Do u want to Continue(y/n) : n

    Menu : 8  -> Display
    (10)--(Red->0) (20)--(Black->1) (30)--(Red->0)

    Menu : 3  -> Search
    Enter Element to search : 20
    The Element - '20' Found...

    Menu : 4  -> Find Minimum
    The Minimum Element in Tree is : 10

    Menu : 6  -> Find Maximum
    The Maximum Element in Tree is : 30

    Menu : 2  -> Delete
    Enter the Element to delete : 20
    Element deleted Successfully...
    Tree after delete:
    (10)--(Black->1) (30)--(Black->1)

    Menu : 5  -> Delete Minimum
    The element deleted Successfully...

    Menu : 7  -> Delete Maximum
    The element deleted Successfully...

    Menu : 9  -> Exit
    Conform to exit (Y/N) : y

    Program Terminated Successfully.......

    $ make clean
    rm -f main.o fun.o a.out

---

## 🧩 Edge Cases Handled

- 🚫 Empty tree — "List is Empty..." for display, min, max, delete
- 🔁 Duplicate insert — rejected with FAILURE, node freed
- ❓ Missing delete — "Element Not Found..."
- ⚠️ Invalid menu — "Choose a Valid Option....."
- 🚪 Exit confirmation — Y/N prompt before quitting
- 🌱 Deleting from single-node tree
- 🌿 Deleting root with one child
- 🌳 Deleting root with two children
- ⚖️ Rebalancing after every insert and delete

---

## 👤 Author

**Vangimalla Naveen Kumar Reddy**
- 💻 Language: C

---

## 📬 Contact

- 💼 LinkedIn: https://www.linkedin.com/in/naveen-reddy-vangimalla
- 📧 Email: naveenreddy.vangimalla@gmail.com

> ✏️ Replace the LinkedIn and email above with your actual profile URL and email address before uploading.

---

## 📜 License

This project is open source and available for educational purposes. 🎓

---

⭐ If you found this project helpful, please give it a star on GitHub! ⭐
