# 04 — Red-Black Trees: Worked Traces

Notation: `K[R]` means key K colored red; `K[B]` colored black.

## Trace 1 — Insert sequence: 10, 20, 30, 15, 25

### Insert 10
```
10[B]    (root forced black)
```

### Insert 20
Insert as red right child of 10.
```
   10[B]
      \
      20[R]
```
Parent (10) is black → no fix-up needed.

### Insert 30 → triggers Case 3 (RR shape, uncle = NIL = black)
BST insert:
```
   10[B]
      \
      20[R]
         \
         30[R]    ← two reds in a row (20 and 30)
```

Fix-up at z = 30, p = 20, g = 10, u = NIL (black). z is the right child of p, p is the right child of g → outside → **Case 3 (RR)**.

Recolor p (20) → black, g (10) → red. Left-rotate at g.

```
   20[B]
   /   \
10[R]  30[R]
```

Root (20) is already black. Done.

### Insert 15 → triggers Case 1 (uncle red, just recolor)
BST insert: 15 goes as right child of 10.
```
       20[B]
       /   \
    10[R]  30[R]
       \
       15[R]    ← two reds: 10 and 15
```

Fix-up at z = 15, p = 10, g = 20, u = 30 (RED) → **Case 1**.

Recolor p (10) → black, u (30) → black, g (20) → red. Move z up to 20.

```
       20[R]    ← now z = 20
       /   \
    10[B]  30[B]
       \
       15[R]
```

z = 20 is root; loop ends. Color root black:

```
       20[B]
       /   \
    10[B]  30[B]
       \
       15[R]
```

### Insert 25 → triggers Case 1 again
BST insert: 25 goes as left child of 30.
```
       20[B]
       /   \
    10[B]  30[B]
       \   /
       15[R] 25[R]    (no violation yet — parent 30 is black)
```

Actually parent (30) is BLACK, so no fix-up. Final tree:

```
       20[B]
       /   \
    10[B]  30[B]
       \   /
     15[R] 25[R]
```

All five properties hold. ✓

---

## Trace 2 — Insert that triggers Case 2 (LR / RL)

Start from this tree (built by inserting 50, 30, 70, 20):
```
        50[B]
        /  \
     30[R] 70[R]
     /
   20[B]
```

(Trick: 30 and 70 are red — let's pretend they were left red after an earlier scenario.)

Now insert 25:
```
        50[B]
        /  \
     30[R] 70[R]
     /
   20[B]
      \
      25[R]
```

Wait — 20 is black so 25's parent is black — no fix-up. Let me construct a cleaner Case 2 example.

### Clean Case 2 example

Start with:
```
    20[B]
       \
      30[R]
```

Insert 25 (BST: goes left of 30):
```
    20[B]
       \
      30[R]
      /
    25[R]    ← two reds, p=30 is RIGHT child of g=20, z=25 is LEFT child of p → "inside" → Case 2
```

**Case 2 fix**: rotate at p (right-rotate at 30) to morph into Case 3.

After right-rotate at 30:
```
    20[B]
       \
      25[R]
         \
         30[R]    ← now z=30 is on the outside → Case 3
```

(Equivalently, you can think of z swapping with p so the "new z" is now what was p.)

**Case 3 fix**: recolor p (25) → black, g (20) → red, then left-rotate at g.

```
    25[B]
    /   \
20[R]   30[R]
```

Root (25) is already black. ✓

This is the **RL** case in AVL terms — same intuition: a zig-zag needs two rotations.

---

## Trace 3 — Show property 5 (black-height) on a tree

Tree:
```
       20[B]                   bh from root (excluding root) = 2
       /   \                   (count black nodes from root down to NIL)
    10[B]  30[B]
       \   /
     15[R] 25[R]
```

Paths from root 20 to NIL:
- 20 → 10 → NIL_left:   blacks visited from below 20 = 10, NIL = **2**
- 20 → 10 → 15 → NIL:   blacks below 20 = 10, NIL = **2** (15 is red, skipped)
- 20 → 30 → 25 → NIL:   blacks below 20 = 30, NIL = **2**
- 20 → 30 → NIL_right:  blacks below 20 = 30, NIL = **2**

All paths have black-height 2 ✓ (property 5 holds).

---

## How to answer *"on this iteration..."* RB questions

For a fix-up step, state:

1. **Where z is** (the red node currently violating property 4).
2. **What p (parent), g (grandparent), u (uncle) are**, and **u's color**.
3. **Which case applies**:
   - Case 1: u is RED → recolor p, u to black; g to red; move z up to g.
   - Case 2: u is BLACK; z is on the inside → rotate at p; convert to Case 3.
   - Case 3: u is BLACK; z is on the outside → recolor p (black), g (red); rotate at g.
4. **Effect on z and what comes next**: either loop continues (Case 1), or fix-up ends after a rotation (Cases 2/3).
