
---

## DEVLOG.md
```markdown
# Developer Log (DEVLOG.md)
## Monopoly Board Simulator (Spring 2026)
Minimum 6 entries. Each entry documents learning and reasoning.

---

### Entry 1
**Date:** 2026-03-01  
**Entry Type:** Engineering Decision  
**Task worked on:** Chose data model and overall approach  
**Issue or decision:** Whether to use an array/vector or a pointer-based circular list.  
**Error message / symptom (if applicable):** N/A  
**What I tried:** Thought about using a `vector<MonopolySpace>` (easy) but that would let me use indexing and modulo math which violates the assignment intent. Also considered a doubly-linked list for easier deletion.  
**Fix / resolution (or final decision):** Decided on a circular *singly* linked list with `head`, `tail`, and a `player` pointer. Tradeoff: deletion needs a `prev` during traversal, but the approach matches the project requirement to practice pointer traversal.  
**Commit(s):** `design-board-structure`

---

### Entry 2
**Date:** 2026-03-02  
**Entry Type:** Bug Fix  
**Task worked on:** addSpace implementation and maintaining circular invariant  
**Issue or decision:** First version left `tail->nextNode` wrong after inserting the second node which caused print loops.  
**Error message / symptom (if applicable):** Print traversals either skipped nodes or entered infinite loops.  
**What I tried:** Added special-case code for empty list initialization and made sure new tail always points back to head. Inserted debug prints of pointer addresses while testing.  
**Fix / resolution (or final decision):** Ensured that after any insertion `tail->nextNode == headNode`. Also set `playerNode` to `headNode` when first node is added.  
**Commit(s):** `fix-addspace-ring-bug`

---

### Entry 3
**Date:** 2026-03-03  
**Entry Type:** Edge Case / Testing  
**Task worked on:** Implement move() and pass-GO counting  
**Issue or decision:** An initial attempt used index math `(pos + steps) % size` (index-based) which violates pointer traversal requirement and produced incorrect pass-GO detection.  
**Error message / symptom (if applicable):** passGoCount was wrong and movement could land on incorrect nodes in tests.  
**What I tried:** Rewrote the move logic to perform `steps` increments of `playerNode = playerNode->nextNode` and increment `passGoCount` when the player lands on `headNode`. Used fixed dice rolls to test edge cases near the tail.  
**Fix / resolution (or final decision):** Final `move(int)` updates the player pointer node-by-node; `passGoCount` increments exactly when `playerNode == headNode`. Added tests in `main()` to check wrapping behavior.  
**Commit(s):** `fix-move-and-passgo`

---

### Entry 4
**Date:** 2026-03-04  
**Entry Type:** Bug Fix  
**Task worked on:** removeByName correctness (head, tail, only-node)  
**Issue or decision:** Deleting the head or tail left `tail->nextNode` stale or left player pointing to freed memory.  
**Error message / symptom (if applicable):** After deletion, traversals crashed or produced a corrupted list.  
**What I tried:** Implemented deletion while tracking both `cur` and `prev` pointers. Wrote separate code paths for deleting the only node vs head vs tail vs middle. Also moved player forward if their node was deleted.  
**Fix / resolution (or final decision):** Centralized deletion logic: update head/tail as needed and adjust `playerNode`. Verified behavior by removing head/tail in small boards.  
**Commit(s):** `fix-removebyname-edgecases`

---

### Entry 5
**Date:** 2026-03-05  
**Entry Type:** Edge Case / Testing  
**Task worked on:** addMany and enforcing MAX_SPACES exactly  
**Issue or decision:** Need to ensure `addMany` stops exactly at 40 and never corrupts list state if input has more than 40 items.  
**Error message / symptom (if applicable):** Attempting to add more than 40 could previously cause a memory leak or pointer inconsistency.  
**What I tried:** Implemented `addMany` to check `nodeCount >= MAX_SPACES` in the loop and also rely on `addSpace` returning `false` if full. Performed a stress test by trying to add 100 generated spaces and validated final `size() == 40`.  
**Fix / resolution (or final decision):** `addMany` stops when capacity reached and returns the number added. Added safety checks both in `addMany` and `addSpace`.  
**Commit(s):** `addmany-capacity-test`

---

### Entry 6
**Date:** 2026-03-06  
**Entry Type:** Engineering Decision  
**Task worked on:** Printing / demo output choices for graders  
**Issue or decision:** Need deterministic, safe printing for graders (avoid infinite loops, keep output compact).  
**Error message / symptom (if applicable):** N/A  
**What I tried:** Considered printing until `nullptr` (not applicable), printing until seeing the head again, or printing a fixed count.  
**Fix / resolution (or final decision):** Implemented `printFromCurrent(int count)` which prints `min(count, nodeCount)` nodes starting from the player's current spot, and `printPlayerSpace()` for concise landed-space output. This avoids infinite loops and gives deterministic output.  
**Commit(s):** `print-safety-and-utils`

---