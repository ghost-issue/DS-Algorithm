from collections.abc import Iterator
from typing import List, Optional
from py import BST # 把Height 改成 null path length

# key
# min-heap
# height 改 null path length
class LeftHeap(BST.BST):
    def __init__(self, ls: list[BST.Node]) -> None: # heapify
        if isinstance(ls, list) and len(ls) > 0:
            self.root = ls.pop()
            for node in ls:
                self.insert(node)
        else:
            self.root = None

    def mini(self):
        return self.root

    def extractmin(self):
        if isinstance(self.root, BST.Node):
            data = self.root.key
            left = self.root.left
            right = self.root.right
            if isinstance(left, BST.Node):
                left.parent = None
            if isinstance(right, BST.Node):
                right.parent = None
            self.root = merge(left, right)
            return data
        else:
            return None

    def insert(self, node):
        self.root = merge(self.root, node)

    def decreasekey(self, node: BST.Node, key):
        if node.key:
            node.key = key

            parent = node.parent
            node.parent = None
            if isinstance(parent, BST.Node):
                if parent.left == node:
                    parent.left = None
                else:
                    parent.right = None

            self.root = merge(self.root, node)


def merge(node1: Optional[BST.Node]=None, node2: Optional[BST.Node]=None):
    if isinstance(node1, BST.Node) and isinstance(node2, BST.Node):
        if node1.key <= node2.key:
            if isinstance(node1.right, BST.Node):
                node1.right.parent = None
            node1.right = merge(node1.right, node2)

            if BST.Npl(node1.left) < BST.Npl(node1.right):
                node1.left, node1.right = node1.right, node1.left
            return node1
        else:
            if isinstance(node2.right, BST.Node):
                node2.right.parent = None
            node2.right = merge(node2.right, node1)

            if BST.Npl(node2.left) < BST.Npl(node2.right):
                node2.left, node2.right = node2.right, node2.left
            return node2
    elif isinstance(node1, BST.Node):
        return node1
    elif isinstance(node2, BST.Node):
        return node2
    else:
        return None
