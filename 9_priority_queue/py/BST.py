# Binary Search Tree
class Node:
    def __init__(
        self, key, size=1, npl=0, parent=None, left=None, right=None
    ) -> None:
        self.key = key
        self.size = size
        self.npl = npl
        self.parent = parent
        self.left = left
        self.right = right

def Npl(node): # null path length(npl)
    return node.npl if isinstance(node, Node) else -1

def Size(node):
    return node.size if isinstance(node, Node) else 0


class BST:
    def __init__(self, root: Node) -> None:
        self.root = root

    def Search(self, key):
        current = self.root

        while isinstance(current, Node) and current.key != key:
            if current.key < key:
                current = current.right
            else:
                current = current.left

        return current

    def Min(self, current: Node):
        while isinstance(current.left, Node):
            current = current.left

        return current

    def Max(self, current: Node):
        while isinstance(current.right, Node):
            current = current.right

        return current

    def Predecessor(self, x):
        current = self.Search(x)
        previous = None

        if isinstance(current, Node):
            if isinstance(current.left, Node):
                previous = self.Max(current.left)
            elif isinstance(current.parent, Node):
                previous = current.parent
                while previous and current.key < previous.key:
                    previous = previous.parent
            else:
                previous = None

        return previous

    def Successor(self, x):
        current = self.Search(x)
        preceding = None

        if isinstance(current, Node):
            if isinstance(current.right, Node):
                preceding = self.Min(current.right)
            elif isinstance(current.parent, Node):
                preceding = current.parent
                while preceding and current.key > preceding.key:
                    preceding = preceding.parent
            else:
                preceding = None

        return preceding

    def OutputSorted(self, current=None):
        if isinstance(current, Node):
            self.OutputSorted(current.left)
            print(f"key: {current.key} size: {current.size}")
            self.OutputSorted(current.right)

    def Select(self, current=None, i=0):
        left_size = 0

        if isinstance(current, Node):
            # out of tree
            if current.size < i:
                return None
            elif isinstance(current.left, Node):
                left_size = current.left.size

            # in root
            if left_size + 1 == i:
                return current.key
            # in left subtree
            elif left_size + 1 > i:
                return self.Select(current.left, i)  # can't loss return
            # in right subtree
            else:
                return self.Select(
                    current.right, i - (left_size + 1)
                )  # can't loss return
        else:
            return None

    def updateNpl(self, current): # null path length(npl)
        while isinstance(current, Node):
            current.npl = 1 + min(
                Npl(current.left), Npl(current.right)
            )
            current = current.parent

    def Insert(self, key):
        current = self.root

        while isinstance(current, Node) and current.key != key:
            if current.key > key:
                if not isinstance(current.left, Node):
                    current.left = Node(key, size=1, parent=current)
                    break
                else:
                    current = current.left
            else:
                if not isinstance(current.right, Node):
                    current.right = Node(key, size=1, parent=current)
                    break
                else:
                    current = current.right

        self.updateNpl(current)
        while isinstance(current, Node):
            current.size = current.size + 1
            current = current.parent

    def Delete(self, key):
        current = self.Search(key)

        if isinstance(current, Node):
            # 0 subtree
            if not current.left and not current.right:
                if isinstance(current.parent, Node):
                    if current.parent.left == current:
                        current.parent.left = None
                    else:
                        current.parent.right = None
                # only root in tree
                else:
                    self.root = Node("X")
                    current = None
                    print("Empty Tree")
            # 1 subtree
            elif not current.right and isinstance(current.left, Node):
                if isinstance(current.parent, Node):
                    if current.parent.left == current:
                        current.parent.left = current.left
                        current.left.parent = current.parent
                    else:
                        current.parent.right = current.left
                        current.left.parent = current.parent
                else:
                    current = current.left
                    current.parent = None
            elif not current.left and isinstance(current.right, Node):
                if isinstance(current.parent, Node):
                    if current.parent.left == current:
                        current.parent.left = current.right
                        current.right.parent = current.parent
                    else:
                        current.parent.right = current.right
                        current.right.parent = current.parent
                else:
                    current = current.right
                    current.parent = None
            # 2 subtrees
            else:
                previous = self.Predecessor(current.key)

                if isinstance(previous, Node):
                    tmp = previous
                    current.key = previous.key
                    previous = current
                    current = tmp

                    if isinstance(current.parent, Node):
                        if current.parent.left == current:
                            current.parent.left = current.left
                        else:
                            current.parent.right = current.left

                        if isinstance(current.left, Node):
                            current.left.parent = current.parent

        self.updateNpl(current)
        while isinstance(current, Node):
            current.size = current.size - 1
            current = current.parent
