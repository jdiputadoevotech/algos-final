# 03 — Skip List: Worked Traces

## Setup

`MAX_LEVEL = 3` (levels 0, 1, 2, 3 — four total). `p = 1/2`.

Start with the following skip list already built (for a deterministic trace):

```
Level 3:  H ──────────────────────────────────────────── NIL
Level 2:  H ──────── 20 ──────────────── 50 ──────────── NIL
Level 1:  H ─── 10 ─ 20 ──────────────── 50 ───── 70 ─── NIL
Level 0:  H ─ 5 10 ─ 20 ─ 30 ─ 40 ─ 45 ─ 50 ─ 60 70 ─ 90 NIL
```

Heights: H = 3, 20 = 2, 50 = 2, 10 = 1, 70 = 1, rest = 0.

---

## Trace 1 — Search(45)

Start at H, level 2 (the highest non-empty level).

```
Iteration 1: at H, level 2.
   forward[2] = 20.  20 < 45?  Yes → move forward.
Iteration 2: at 20, level 2.
   forward[2] = 50.  50 < 45?  No → drop down to level 1.
Iteration 3: at 20, level 1.
   forward[1] = 50.  50 < 45?  No → drop down to level 0.
Iteration 4: at 20, level 0.
   forward[0] = 30.  30 < 45?  Yes → move forward.
Iteration 5: at 30, level 0.
   forward[0] = 40.  40 < 45?  Yes → move forward.
Iteration 6: at 40, level 0.
   forward[0] = 45.  45 < 45?  No → drop (already at level 0; stop).
Candidate = forward[0] = 45. 45 == 45 → FOUND.
```

Total: 6 comparisons. (A flat linked list would have taken 8.)

---

## Trace 2 — Search(35) (not present)

```
Iter 1: at H, level 2.  forward[2]=20. 20 < 35? Yes → forward.
Iter 2: at 20, level 2. forward[2]=50. 50 < 35? No → drop.
Iter 3: at 20, level 1. forward[1]=50. 50 < 35? No → drop.
Iter 4: at 20, level 0. forward[0]=30. 30 < 35? Yes → forward.
Iter 5: at 30, level 0. forward[0]=40. 40 < 35? No → stop.
Candidate = 40 ≠ 35 → NOT FOUND.
```

---

## Trace 3 — Insert(33) with random level = 1

### Phase 1: Search and record `update[]`

`update[i]` = last node visited at level `i` whose `forward[i]` we will fix up.

```
Walk:  H(L2) → 20(L2) drop → 20(L1) drop → 20(L0) → 30(L0) stop.
update[2] = 20    (because at level 2 we last sat on 20)
update[1] = 20    (because at level 1 we last sat on 20)
update[0] = 30    (because at level 0 we last sat on 30)
```

### Phase 2: Random level for the new node

Coin flips: 1, 0 → new level = 1. New node 33 has tower of height 1 (i.e., appears in levels 0 and 1).

### Phase 3: Splice into levels 0..1

```
Level 1: 33.forward[1] = update[1].forward[1] = 50.    update[1].forward[1] = 33.
Level 0: 33.forward[0] = update[0].forward[0] = 40.    update[0].forward[0] = 33.
```

### Result

```
Level 3:  H ──────────────────────────────────────────────── NIL
Level 2:  H ──────── 20 ──────────────────── 50 ──────────── NIL
Level 1:  H ─── 10 ─ 20 ────────── 33 ────── 50 ─── 70 ────── NIL
Level 0:  H ─ 5 10 ─ 20 ─ 30 ─ 33 40 ─ 45 ─ 50 ─ 60 70 ─ 90 ─ NIL
```

---

## Trace 4 — Delete(50)

### Phase 1: search and record update[]

```
update[2] = 20      (last at level 2: forward[2] of 20 is 50)
update[1] = 33      (after inserting 33; before that it was 20)
update[0] = 45      (last before 50 at level 0)
```

### Phase 2: splice out

50 has height 2 (levels 0..2). For each of those levels, set `update[i].forward[i] = 50.forward[i]`:

```
Level 2: update[2].forward[2] = 20.forward[2] = 50.forward[2] = NIL
Level 1: update[1].forward[1] = 33.forward[1] = 50.forward[1] = 70
Level 0: update[0].forward[0] = 45.forward[0] = 50.forward[0] = 60
```

Free node 50. Done.

---

## How to answer *"on this iteration..."* skip list questions

1. State **current node** and **current level**.
2. Read `current.forward[level]`. Compare its key to the target.
3. Say: *forward* (key smaller, advance) or *drop* (key ≥ target, go down a level).
4. Stop when you drop below level 0; the candidate is `current.forward[0]`.

This pattern is the same for search/insert/delete — they all start with the same walk.
