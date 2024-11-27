from typing import List, Optional


# entry = [key, value]
# min-heap
class Node:
    def __init__(self, entry: Optional[List] = None) -> None:
        self.entry = entry
        self.child: Optional[Node] = None  # first child
        self.sibling: Optional[Node] = None  # right sibling
        self.parent: Optional[Node] = None  # parent or left sibling


def mini(node: Node):
    while node.parent:
        node = node.parent
    return node


def find_parent(node):
    if isinstance(node, Node) and isinstance(node.parent, Node):
        if node.parent.child == node:
            return node.parent
        else:
            return find_parent(node.parent)
    else:
        return None


def meld(node1, node2):
    if isinstance(node1, Node) and isinstance(node2, Node):
        if node1.entry and node2.entry:
            if node1.entry[0] <= node2.entry[0]:
                child = node1.child
                node1.child = node2
                node2.parent = node1
                node2.sibling = child
                if isinstance(child, Node):  # left sibling
                    child.parent = node2
                return node1
            else:
                child = node2.child
                node2.child = node1
                node1.parent = node2
                node1.sibling = child
                if isinstance(child, Node):  # left sibling
                    child.parent = node1
                return node2
    elif isinstance(node1, Node):
        return node1
    elif isinstance(node2, Node):
        return node2
    else:
        return None


def insert(node: Node, k, v):
    new_node = Node([k, v])

    meld(node, new_node)


def divide(node):
    if isinstance(node, Node) and isinstance(
        node.sibling, Node
    ):  # meld()前，要清除兩個node之間的關係
        sibling = node.sibling
        node.sibling = None
        sibling.parent = None  # left sibling
        other = sibling.sibling
        sibling.sibling = None
        if isinstance(other, Node):  # left sibling
            other.parent = None
        return meld(divide(other), meld(node, sibling))
    else:
        return node


def divideO(node):  # simple way?
    if isinstance(node, Node):
        sibling = node.sibling
        node.sibling = None
        if isinstance(sibling, Node):  # left sibling
            sibling.parent = None
        return meld(divide(sibling), node)
    else:
        return node


def extractmin(node: Node):
    entry = node.entry
    child = node.child
    node.child = None
    if isinstance(child, Node):
        child.parent = None
    node = divide(child)  # why return root?
    return entry


def decreasekey(root: Node, x: Node, key):
    if x.entry:
        x.entry[0] = key

        sibling = x.sibling
        parent = x.parent  # parent or left sibling
        x.parent = None
        x.sibling = None
        if isinstance(parent, Node):
            if parent.child == x:
                parent.child = sibling
            elif parent.sibling == x:
                parent.sibling = sibling
            elif isinstance(sibling, Node):
                sibling.parent = parent
        meld(root, x)
    else:
        return root
