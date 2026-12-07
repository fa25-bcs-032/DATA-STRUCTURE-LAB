# Lab Midterm (Group B): Traces and Diagrams

CSC211 Data Structures & Algorithms Lab. Each trace below matches the output of the program in this folder.

---

## Question 1: Stack using two queues (q1, q2)

**Method (costly push):** to push `x`, enqueue `x` into the empty `q2`, move every element of `q1` into `q2`, then swap `q1` and `q2`. The newest element is now at the **front** of `q1`, so `pop()` and `top()` only dequeue or look at the front of `q1`.

Queues are shown front → rear.

| Operation | Returns | q1 (front → rear) | q2 |
|-----------|---------|-------------------|----|
| push(15) | | [15] | [ ] |
| push(25) | | [25, 15] | [ ] |
| push(35) | | [35, 25, 15] | [ ] |
| pop() | 35 | [25, 15] | [ ] |
| push(45) | | [45, 25, 15] | [ ] |
| top() | 45 | [45, 25, 15] | [ ] |
| pop() | 45 | [25, 15] | [ ] |

Inside push(45), for example:

| Step | q1 | q2 |
|------|----|----|
| enqueue 45 into q2 | [25, 15] | [45] |
| move 25 from q1 to q2 | [15] | [45, 25] |
| move 15 from q1 to q2 | [ ] | [45, 25, 15] |
| swap q1 and q2 | [45, 25, 15] | [ ] |

**How this gives LIFO:** every push puts the new value at the front of the queue, ahead of all older values. A queue always removes from the front, so the value removed first is the one pushed last. That is exactly LIFO.

---

## Question 2 Part A: AVL tree manual trace

Keys in order: **90, 30, 80, 70, 50, 60, 40, 100, 120, 20, 10, 110**

Balance factor (bf) = height(left) − height(right). A node is unbalanced when bf is +2 or −2.

**Insert 90, 30**: no imbalance.
```
    90
   /
  30
```

**Insert 80**: node **90**, bf = **+2**. 80 went into the *right* subtree of 90's *left* child → **LR case**. Left rotate at 30, then right rotate at 90.
```
Before:        After:
    90           80
   /            /  \
  30          30    90
    \
     80
```

**Insert 70**: no imbalance.
```
      80
     /  \
   30    90
     \
      70
```

**Insert 50**: node **30**, bf = **−2**. 50 went into the *left* subtree of 30's *right* child → **RL case**. Right rotate at 70, then left rotate at 30.
```
      80
     /  \
   50    90
  /  \
30    70
```

**Insert 60**: node **80**, bf = **+2**. 60 went into the *right* subtree of 80's *left* child (50) → **LR case**. Left rotate at 50, then right rotate at 80.
```
Before:                 After:
        80                    70
       /  \                 /    \
     50    90             50      80
    /  \                 /  \       \
  30    70             30    60      90
       /
     60
```

**Insert 40**: no imbalance (30 has bf −1, 50 has bf +1, 70 has bf +1).
```
          70
        /    \
      50      80
     /  \       \
   30    60      90
     \
      40
```

**Insert 100**: node **80**, bf = **−2**. 100 went into the *right* subtree of 80's *right* child → **RR case**. Left rotate at 80.
```
          70
        /    \
      50      90
     /  \    /  \
   30   60  80  100
     \
      40
```

**Insert 120, 20**: no imbalance.
```
            70
         /      \
       50        90
      /  \      /  \
    30    60   80  100
   /  \              \
 20    40            120
```

**Insert 10**: node **50**, bf = **+2**. 10 went into the *left* subtree of 50's *left* child → **LL case**. Right rotate at 50.
```
              70
           /      \
         30        90
        /  \      /  \
      20    50   80  100
     /     /  \        \
   10    40    60      120
```

**Insert 110**: node **100**, bf = **−2**. 110 went into the *left* subtree of 100's *right* child (120) → **RL case**. Right rotate at 120, then left rotate at 100.

### Final AVL tree
```
              70
           /      \
         30        90
        /  \      /  \
      20    50   80   110
     /     /  \       /  \
   10    40    60   100  120
```

- Preorder: 70 30 20 10 50 40 60 90 80 110 100 120
- Inorder: 10 20 30 40 50 60 70 80 90 100 110 120
- Height: 4

**Rotations used:** LR (at 90), RL (at 30), LR (at 80), RR (at 80), LL (at 50), RL (at 100).

---

## Question 3 Part A: Pointer trace of reverseList

List: 10 → 20 → 30 → 40 → 50 → NULL

Each iteration does: `next = curr->next; curr->next = prev; prev = curr; curr = next;`

| After | prev | curr | next | Reversed part so far |
|-------|------|------|------|----------------------|
| Start | NULL | 10 | NULL | (nothing) |
| Iteration 1 | 10 | 20 | 20 | 10 → NULL |
| Iteration 2 | 20 | 30 | 30 | 20 → 10 → NULL |
| Iteration 3 | 30 | 40 | 40 | 30 → 20 → 10 → NULL |
| Iteration 4 | 40 | 50 | 50 | 40 → 30 → 20 → 10 → NULL |
| Iteration 5 | 50 | NULL | NULL | 50 → 40 → 30 → 20 → 10 → NULL |

The loop stops when curr is NULL. Then `head = prev` (50).

**Result:** 50 → 40 → 30 → 20 → 10 → NULL

## Question 3 Part B: deleteAlternate

Input: 10 → 20 → 30 → 40 → 50 → 60 → NULL
Output: **10 → 30 → 50 → NULL**

The program also checks these cases: an empty list stays empty, a single node stays as it is, and 1 → 2 → 3 → 4 → 5 becomes 1 → 3 → 5.
