import hashlib

class MerkleNode:
    def __init__(self, data=None, left=None, right=None):
        self.data = data
        self.left = left
        self.right = right

def hash_data(data):
    return hashlib.sha256(data.encode('utf-8')).hexdigest()

def create_leaf_node(data):
    return MerkleNode(data=hash_data(data))

def create_internal_node(left, right):
    combined_hash = left.data + right.data
    return MerkleNode(data=hash_data(combined_hash), left=left, right=right)

def build_merkle_tree(leaf_nodes):
    if len(leaf_nodes) == 1:
        return leaf_nodes[0]
    if len(leaf_nodes) % 2 == 1:
        leaf_nodes.append(leaf_nodes[-1])
    parent_nodes = []
    for i in range(0, len(leaf_nodes), 2):
        parent_nodes.append(create_internal_node(leaf_nodes[i], leaf_nodes[i + 1]))
    return build_merkle_tree(parent_nodes)

transactions = [
    'Tx1: Alice -> Bob 100 BTC',
    'Tx2: Bob -> Charlie 50 BTC',
    'Tx3: Charlie -> Dave 25 BTC',
    'Tx4: Dave -> Eve 10 BTC'
]

leaf_nodes = []
for tx in transactions:
    leaf_nodes.append(create_leaf_node(tx))

root = build_merkle_tree(leaf_nodes)
print("Merkle Root Hash: ")
print(root.data)
