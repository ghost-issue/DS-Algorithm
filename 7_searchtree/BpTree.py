from typing import Optional, List
import queue


# leaf has empty keys
# internal node has empty pair
class Node:
    # Again mutable [] {} arguments
    def __init__(self, keys : Optional[List] = None, child : Optional[List] = None) -> None:
        self.keys = keys if keys is not None else []
        self.child = child if child is not None else []
        self.pair = {}
        self.parent: Optional[Node] = None
        self.followup: Optional[Node] = None


class BpTree:
    def __init__(self, order=3) -> None:
        self.root = Node()
        self.root.child.insert(0, None)
        self.prev: Optional[Node] = None
        self.size = 0
        self.order = order

    def isLeaf(self, node):
        if not node.child[0]:
            return True
        else:
            return False

    def hasParent(self, node):
        if isinstance(node, Node):
            return isinstance(node.parent, Node)
        else:
            return False

    def hasSibling(self, node):
        if self.hasParent(node):
            if node.parent.child != node:
                return True

        return False

    def hasLSibling(self, node):
        if self.hasSibling(node):
            for i in range(1, len(node.parent.child)):
                if node.parent.child[i] == node:
                    self.prev = node.parent.child[i - 1]
                    return True

        return False

    def hasRSibling(self, node):
        if self.hasSibling(node):
            for i in range(0, len(node.parent.child) - 1):
                if node.parent.child[i] == node:
                    self.prev = node.parent.child[i + 1]
                    return True

        return False

    def isNChild(self, node):
        if self.hasParent(node):
            for i in range(len(node.parent.child)):
                if node.parent.child[i] == node:
                    return i

        return None

    def isNKey(self, node, key):
        if isinstance(node, Node):
            for i in range(len(node.keys)):
                if node.keys[i] == key:
                    return i

        return None

    def getDictKey(self, d: dict, i: int):
        for k in d.keys():
            if i == 0:
                return k
            i = i - 1

        return None

    def solveOverflow(self, node):
        if isinstance(node, Node) and len(node.child) > self.order:
            node_index = self.order // 2
            p = node.parent
            print("Overflow")

            if isinstance(p, Node):
                new_right = Node()
                new_right.parent = p
                parent_index = self.isNChild(node)

                if self.isLeaf(node):
                    parent_key = self.getDictKey(node.pair, node_index)
                else:
                    parent_key = node.keys[node_index]

                p.keys.insert(parent_index, parent_key)
                p.child.insert(parent_index + 1, new_right)

                # pair or keys
                if self.isLeaf(node):
                    new_right.pair = {
                        key: value
                        for key, value in node.pair.items()
                        if key >= parent_key
                    }
                    node.pair = {
                        key: value
                        for key, value in node.pair.items()
                        if key < parent_key
                    }
                    new_right.pair = dict(sorted(new_right.pair.items()))
                    node.pair = dict(sorted(node.pair.items()))
                    new_right.followup = node.followup
                    node.followup = new_right
                else:
                    new_right.keys = [key for key in node.keys if key > parent_key]
                    node.keys = [key for key in node.keys if key < parent_key]

                # child
                for i in range(node_index + 1, len(node.child)):
                    if isinstance(node.child[-1], Node):
                        node.child[-1].parent = new_right
                    new_right.child.insert(0, node.child.pop())
                if self.isLeaf(node):
                    new_right.child.insert(0, node.child[-1])

                self.solveOverflow(p)
            else:
                new_right = Node()
                if self.isLeaf(node):
                    parent_key = self.getDictKey(node.pair, node_index)
                else:
                    parent_key = node.keys[node_index]
                new_root = Node(keys=[parent_key], child=[node, new_right])

                node.parent = new_root
                new_right.parent = new_root

                # pair or keys
                if self.isLeaf(node):
                    new_right.pair = {
                        key: value
                        for key, value in node.pair.items()
                        if key >= parent_key
                    }
                    node.pair = {
                        key: value
                        for key, value in node.pair.items()
                        if key < parent_key
                    }
                    new_right.pair = dict(sorted(new_right.pair.items()))
                    node.pair = dict(sorted(node.pair.items()))
                    node.followup = new_right
                else:
                    new_right.keys = [key for key in node.keys if key > parent_key]
                    node.keys = [key for key in node.keys if key < parent_key]

                # child
                for i in range(node_index + 1, len(node.child)):
                    if isinstance(node.child[-1], Node):
                        node.child[-1].parent = new_right
                    new_right.child.insert(0, node.child.pop())
                if self.isLeaf(node):
                    new_right.child.insert(0, node.child[-1])

                self.root = new_root

    def solveUnderflow(self, node):
        underbound = self.order // 2

        while isinstance(node, Node) and len(node.child) < underbound + 1:
            print("Underflow")

            if self.hasRSibling(node):
                p = node.parent
                parent_index = self.isNChild(node)

                if len(self.prev.child) > underbound + 1:
                    if self.isLeaf(node): # node maybe empty as internal nodes
                        mini_key = min(self.prev.pair.keys())
                        node.pair[mini_key] = self.prev.pair.pop(mini_key)
                        p.keys.pop(parent_index)
                        p.keys.insert(parent_index, min(self.prev.pair.keys()))
                    else:
                        node.keys.append(p.keys[parent_index])
                        p.keys.pop(parent_index)
                        p.keys.insert(parent_index, self.prev.keys.pop(0))
                    if isinstance(self.prev.child[0], Node):
                        self.prev.child[0].parent = node
                    node.child.append(self.prev.child.pop(0))
                    break
                else:
                    if self.isLeaf(node):
                        node.pair.update(self.prev.pair)
                        p.keys.pop(parent_index)
                        p.child.pop(parent_index + 1)
                        self.prev.pair.clear()
                    else:
                        node.keys.append(p.keys.pop(parent_index))
                        p.child.pop(parent_index + 1)
                        node.keys.extend(self.prev.keys)
                        self.prev.keys.clear()

                    for child in self.prev.child:
                        node.child.append(child)
                        if isinstance(child, Node):
                            child.parent = node
                    self.prev.child.clear()
                    if self.isLeaf(node):
                        node.child.pop()

                    node.followup = self.prev.followup
                    node = p
            elif self.hasLSibling(node):
                p = node.parent
                parent_index = self.isNChild(self.prev)

                if self.isLeaf(self.prev):
                    self.prev.pair.update(node.pair)
                    p.keys.pop(parent_index)
                    p.child.pop(parent_index + 1)
                    node.pair.clear()
                else:
                    self.prev.keys.append(p.keys.pop(parent_index))
                    p.child.pop(parent_index + 1)
                    self.prev.keys.extend(node.keys)
                    node.keys.clear()

                for child in node.child:
                    self.prev.child.append(child)
                    if isinstance(child, Node):
                        child.parent = self.prev
                node.child.clear()
                if self.isLeaf(self.prev):
                    self.prev.child.pop()

                self.prev.followup = node.followup
                node = p
            else:
                if len(node.child) == 1 and node.child[0]:
                    self.root = node.child[0]
                    self.root.parent = None
                    break


    def Min(self, node):
        if isinstance(node, Node):
            while isinstance(node.child[0], Node):
                node = node.child[0]

        return node

    def Max(self, node):
        if isinstance(node, Node):
            while isinstance(node.child[-1], Node):
                node = node.child[-1]

        return node

    def Sequence(self):
        current = self.Min(self.root)

        while isinstance(current, Node):
            print(current.pair)
            current = current.followup

    def LevelorderKey(self):
        q = queue.Queue()
        q.put(self.root)

        while not q.empty() and self.size > 0:
            current = q.get()

            print(current.keys)

            for child in current.child:
                if not self.isLeaf(child):
                    q.put(child)

    def Predecessor(self, node, key): # node: internal node
        i = self.isNKey(node, key)
        if i >= 0 and node.child[0]:
            prev = node.child[i]
            while prev.child[-1]:
                prev = prev.child[-1]
            node = prev

        return node

    def Successor(self, node, key): # node: internal node
        i = self.isNKey(node, key)
        if i >= 0 and node.child[0]:
            followup = node.child[i + 1]
            while followup.child[0]:
                followup = followup.child[0]
            node = followup

        return node

    def Search(self, key):
        current = self.root
        self.prev = None

        while isinstance(current, Node):
            c = 0
            k = 0
            while c < len(current.child) and k < len(current.keys):
                if current.keys[k] == key:
                    return self.Successor(current, key)
                elif current.keys[k] < key:
                    c = c + 1
                else:
                    break

                k = k + 1

            self.prev = current
            current = current.child[c]

        return current

    def Insert(self, key, value):
        v = self.Search(key)
        if isinstance(v, Node) or key in self.prev.pair:
            print(f"{key} is exist in Tree!")
        else:
            self.prev.pair[key] = value
            self.prev.child.append(None)

            self.prev.pair = dict(sorted(self.prev.pair.items()))
            self.solveOverflow(self.prev)
            self.size = self.size + 1

    def Delete(self, key):
        v = self.Search(key)
        if isinstance(v, Node):
            del v.pair[key]
            v.child.pop()
            self.solveUnderflow(v)
            self.size = self.size - 1
            return True
        elif key in self.prev.pair:
            del self.prev.pair[key]
            self.prev.child.pop()
            self.solveUnderflow(self.prev)
            self.size = self.size - 1
            return True

        print(f"{key} is not in Tree!")
        return False


# main

tree1 = BpTree()

tree1.Insert(36, "36")
tree1.Insert(77, "77")
tree1.Insert(53, "53")
tree1.Insert(89, "89")
tree1.Insert(19, "19")
tree1.Insert(41, "41")
tree1.Insert(51, "51")
tree1.Insert(75, "75")
tree1.Insert(79, "79")
tree1.Insert(84, "84")
tree1.Insert(97, "97")
tree1.LevelorderKey()
tree1.Sequence()


tree2 = BpTree()
tree2.Insert(36, "36")
tree2.Insert(77, "77")
tree2.Insert(53, "53")
tree2.Insert(89, "89")
tree2.Insert(19, "19")
tree2.Insert(41, "41")
tree2.Insert(51, "51")
tree2.Insert(75, "75")
tree2.Insert(64, "64")
tree2.Insert(79, "79")
tree2.Insert(84, "84")
tree2.Insert(97, "97")
tree2.LevelorderKey()
tree2.Sequence()

tree2.Delete(41)
tree2.Delete(53)
tree2.Delete(75)
tree2.Delete(84)
tree2.Delete(51)
tree2.LevelorderKey()
tree2.Sequence()

tree2.Delete(87)
tree2.Insert(53, "53")
tree2.Insert(64, "64")
tree2.LevelorderKey()
tree2.Sequence()
