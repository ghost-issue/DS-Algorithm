from types import FunctionType
from typing import List, Optional
import random


# entry = [key, value]
class Node:
    def __init__(self, entry: Optional[List] = None) -> None:
        self.entry = entry
        self.prev: Optional[Node] = None
        self.succ: Optional[Node] = None
        self.above: Optional[Node] = None
        self.below: Optional[Node] = None

    # 往後和上增長
    def insert(self, entry, below):
        x = Node(entry)
        x.prev = self
        x.succ = self.succ
        x.below = below
        if isinstance(self.succ, Node):
            self.succ.prev = x
            self.succ = x

        if isinstance(below, Node):
            below.above = x

        return x

    # 為什麼不需要remove()?
    # 因為在skiplist中刪除就會刪除整個上到下的同一個node，所以不用特別刪除上下關係


# Quad Linked list
#           ^
#           |
#      <- Node ->
#           |
#           V
class Quadlist:
    def __init__(self) -> None:
        self.header = Node()  # empty
        self.trailer = Node()  # empty
        self.header.succ = self.trailer
        self.trailer.prev = self.header
        self.size = 0

    def first(self):
        return self.header.succ

    def last(self):
        return self.trailer.prev

    def empty(self):
        return self.size == 0

    def remove(self, node: Node):
        if isinstance(node.prev, Node):
            node.prev.succ = node.succ
        if isinstance(node.succ, Node):
            node.succ.prev = node.prev
        data = node.entry
        self.size = self.size - 1
        return data

    def clear(self):
        while self.size > 0:
            self.remove(self.header.succ)

    def insertAfterAbove(self, entry, prev: Node, below: Optional[Node] = None):
        self.size = self.size + 1
        return prev.insert(entry, below)

    def traverse(self, fun: FunctionType):
        current = self.header.succ

        while current != self.trailer:
            fun(current.entry)


class skiplist:
    def __init__(self, h=4) -> None:
        self.ls = [Quadlist() for i in range(h)]
        self.maxlevel = h - 1  # default: 3, 2, 1, 0
        self.level = 0  # for search() and remove()
        self.previous: Optional[Node] = None  # for search() and put()

        for i in range(h - 1):
            self.ls[i].header.above = self.ls[i + 1].header
            self.ls[i + 1].header.below = self.ls[i].header
            self.ls[i].trailer.above = self.ls[i + 1].trailer
            self.ls[i + 1].trailer.below = self.ls[i].trailer

    def length(self):
        return self.ls[0].size

    def SkipSearch(self, k):
        self.level = self.maxlevel
        self.previous = self.ls[self.level].header
        current = self.ls[self.level].header.succ

        while isinstance(current, Node) and self.level >= 0:
            if current.entry and current.entry[0] == k:
                break
            elif current.entry and current.entry[0] < k:
                self.previous = current
                current = current.succ
            else:  # entry > k or entry == trailer
                current = current.prev.below
                self.level = self.level - 1
                if isinstance(current, Node):
                    self.previous = current
                    current = current.succ
                else:
                    break

        return current

    def put(self, k, v):
        current = self.SkipSearch(k)
        flag = 1  # build up or not
        level = 0
        below: Optional[Node] = None

        if isinstance(current, Node) and current.entry:
            print(f"{k} is in skiplist!")
            current.entry[1] = v
        else:
            while (
                isinstance(self.previous, Node) and level <= self.maxlevel and flag == 1
            ):
                below = self.ls[level].insertAfterAbove([k, v], self.previous, below)
                while not self.previous.above and self.previous.prev:
                    self.previous = self.previous.prev
                self.previous = self.previous.above
                level = level + 1
                flag = random.randint(0, 1)

    def get(self, k):
        current = self.SkipSearch(k)

        if isinstance(current, Node) and current.entry:
            return current.entry[1]
        else:
            return current

    def remove(self, k):
        current = self.SkipSearch(k)

        while isinstance(current, Node) and self.level >= 0:
            self.ls[self.level].remove(current)
            self.level = self.level - 1
            current = current.below
