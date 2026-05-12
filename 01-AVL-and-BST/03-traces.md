# 01 — AVL & BST: Worked Traces

## Trace 1 — BST insert sequence: 50, 30, 70, 20, 40, 60, 80

Starting with empty tree. Each step shows the resulting tree.

```
Insert 50:        50

Insert 30:        50
                 /
                30

Insert 70:        50
                 /  \
                30   70

Insert 20:        50
                 /  \
                30   70
               /
              20

Insert 40:        50
                 /  \
                30   70
               /  \
              20   40

Insert 60:        50
                 /  \
                30   70
               / \   /
              20 40 60

Insert 80:        50
                 /  \
                30   70
               / \   / \
              20 40 60 80
```

This is a **perfectly balanced** BST after this sequence — height = 2.

### In-order traversal: `20, 30, 40, 50, 60, 70, 80` ✓ sorted

---

## Trace 2 — BST degenerate insert: 10, 20, 30, 40, 50

```
After 10:  10
After 20:  10
            \
             20
After 30:  10
            \
             20
              \
               30
...
Final:     10
            \
             20
              \
               30
                \
                 40
                  \
                   50
```

Height = 4 = n−1. Search for 50 is now O(n). **This is why AVL exists.**

---

## Trace 3 — AVL insert sequence: 10, 20, 30, 40, 50, 25

Same numbers as the degenerate BST, but balanced.

### Step 1: Insert 10

```
10  (BF = 0)
```

### Step 2: Insert 20

```
10  (BF = -1)
  \
   20
```

### Step 3: Insert 30 → RR imbalance at 10

```
Before fix:        After left-rotate at 10:
10 (BF = -2)              20
  \                      /  \
   20                   10   30
     \
      30
```

### Step 4: Insert 40

```
       20  (BF = -1)
      /  \
     10   30
            \
             40
```

### Step 5: Insert 50 → RR imbalance at 30

```
Before fix:               After left-rotate at 30:
        20 (-1)                    20 (-1)
       /  \                       /  \
      10   30 (-2)               10   40
              \                      /  \
               40                   30   50
                 \
                  50
```

### Step 6: Insert 25 → LR imbalance at 40

```
Before fix:                After right-rotate at 30:    After left-rotate at 40:
        20 (-2)                    20 (-2)                     20  (0)
       /  \                       /  \                        /  \
      10   40 (+1)               10   40 (+2)                10  25
          /  \                       /   \                       / \
         30   50                    25    50                    20  40
        /                            \                              \
       25                             30                             30,50
```

Wait — careful with that LR. Let me redo step 6 properly.

Before insert: tree is `20(-1) → {10, 40 → {30, 50}}`.
Insert 25: walks `20 → 40 → 30 → 25 left of 30`.

```
After insert (before fix):

         20 (BF = -2)
        /  \
       10   40 (BF = +1)
            / \
          30   50
          /
        25
```

Imbalance at `20`: right-heavy (BF = -2), and `40` is left-heavy (BF = +1). That's an **RL** case.

**Step 6a: Right-rotate at 40 (the child of the unbalanced node)**

```
         20 (BF = -2)
        /  \
       10   30
              \
               40
                \
                 50
       ... and 25 is on left of 30:

         20 (BF = -2)
        /  \
       10   30
            / \
           25  40
                 \
                  50
```

**Step 6b: Left-rotate at 20**

```
            30
           /  \
         20    40
         / \     \
        10 25    50
```

Final: balanced AVL, height = 2. ✓

---

## Trace 4 — BST delete (two-child case): delete 50 from Trace 1's tree

```
Before:               In-order successor = 60 (min of right subtree)
        50
       /  \
      30   70
     / \   / \
    20 40 60 80

Step 1: Copy 60's key into 50's slot:
        60
       /  \
      30   70
     / \   / \
    20 40 60 80    ← duplicate 60, but we now delete the original 60

Step 2: Delete the in-order successor (60 in right subtree):
        60
       /  \
      30   70
     / \     \
    20 40    80
```

---

## How to answer *"on this iteration..."* questions

1. Always restate **what** is being inserted/searched/deleted.
2. State the **current node** being compared.
3. State the **comparison result** (`<`, `>`, `=`).
4. Then state the **next node** or the **action taken**.
5. For AVL/RB: after each insert/delete, walk back up and check balance factor / color at each ancestor.
