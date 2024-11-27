import unittest
from PairHeap import Node, mini, find_parent, meld, insert, divide, divideO, extractmin, decreasekey


class TestMinHeap(unittest.TestCase):

    def setUp(self):
        """Initialize common heap structures for testing."""
        self.node1 = Node([1, "a"])
        self.node2 = Node([2, "b"])
        self.node3 = Node([3, "c"])
        self.node4 = Node([4, "d"])
        self.node5 = Node([5, "e"])

    def test_mini(self):
        """Test the mini function to find the minimum in a tree."""
        self.node1.child = self.node2
        self.node2.sibling = self.node3
        self.node3.sibling = self.node4
        self.node4.sibling = self.node5

        min_node = mini(self.node1)
        self.assertEqual(min_node.entry, [1, "a"])

    def test_find_parent(self):
        """Test finding the parent of a given node."""
        self.node1.child = self.node2
        self.node2.parent = self.node1
        self.node2.sibling = self.node3
        self.node3.parent = self.node2

        parent_node = find_parent(self.node3)
        self.assertEqual(parent_node, self.node1)

    def test_meld(self):
        """Test melding two heaps."""
        self.node1.child = self.node2
        self.node3.child = self.node4

        new_heap = meld(self.node1, self.node3)
        min_node = mini(new_heap)
        self.assertEqual(min_node.entry, [1, "a"])

    def test_insert(self):
        """Test inserting a new entry into the heap."""
        insert(self.node1, 0, "z")
        min_node = mini(self.node1)
        self.assertEqual(min_node.entry, [0, "z"])

    def test_divide(self):
        """Test merging two trees."""
        self.node1.child = self.node2
        self.node2.sibling = self.node3

        divided_root = divide(self.node1)
        min_node = mini(divided_root)
        self.assertEqual(min_node.entry, [1, "a"])

    def test_divideO(self):
        """Test the alternative divide implementation."""
        self.node1.child = self.node2
        self.node2.sibling = self.node3

        divided_root = divideO(self.node1)
        min_node = mini(divided_root)
        self.assertEqual(min_node.entry, [1, "a"])

    def test_extractmin(self):
        """Test extracting the minimum entry."""
        self.node1.child = self.node2
        self.node2.sibling = self.node3
        self.node3.sibling = self.node4

        min_entry = extractmin(self.node1)
        self.assertEqual(min_entry, [1, "a"])
        new_min = mini(self.node2)  # The heap now starts at node2
        self.assertEqual(new_min.entry, [2, "b"])

    def test_decreasekey(self):
        """Test decreasing a key and maintaining heap properties."""
        self.node1.child = self.node2
        self.node2.sibling = self.node3
        self.node2.parent = self.node1
        self.node3.parent = self.node2

        decreasekey(self.node1, self.node3, 0)  # Decrease key of node3 to 0
        min_node = mini(self.node1)
        self.assertEqual(min_node.entry, [0, "c"])


if __name__ == "__main__":
    unittest.main()
