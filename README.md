# DSA Lab Programs 6-10

Data Structures and Applications lab programs (3rd semester), record versions, compile-tested.

| Program | Topic | Language |
|---|---|---|
| 6 | Binary Search Tree: menu-driven insert, search, inorder/preorder/postorder | C |
| 7 | AVL height-balanced tree: LL, LR, RR, RL rotations, sideways display | C |
| 8 | Articulation points: routers whose removal disconnects the network | C |
| 9 | Hashing: H(k) = k mod 20, linear probing, table size 20 | C |
| 10 | Merkle Tree (blockchain): SHA-256 leaf/parent hashing, Merkle root | Python |

## Key ideas
- BST: left subtree smaller, right subtree bigger; inorder gives sorted order; search returns 1 found / 0 not found.
- AVL: balance factor = height(left) - height(right), kept in [-1, 1] by rotations. LL_Rotate fixes LL case with a right rotation; t2 subtree is saved and reattached so nothing is lost.
- Hashing: collision resolved by linear probing, next slot with wrap-around (index+1) % m; -1 marks empty.
- Merkle: leaf = hash(transaction), parent = hash(left hash + right hash); changing any transaction changes the root.

## Run
C programs: `gcc Program6_BST.c -o bst && ./bst`
Python: `python3 Program10_MerkleTree.py`
