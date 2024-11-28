import unittest
from py.BST import BST, Node  # Assuming the BST and Node are in bst.py
from LeftistHeap import LeftHeap, merge  # Assuming LeftHeap and merge are in leftist_heap.py


class TestLeftistHeap(unittest.TestCase):

    def setUp(self):
        """Set up initial Leftist Heap with sample data."""
        self.nodes = [Node(10), Node(20), Node(5), Node(15)]
        self.heap = LeftHeap(self.nodes)  # Heapify the nodes
        self.extra_node = Node(25)

    def test_heapify_on_initialization(self):
        """Test if the heap is correctly initialized."""
        self.assertIsNotNone(self.heap.root)
        self.assertEqual(self.heap.mini().key, 5)  # Minimum key

    def test_mini(self):
        """Test retrieving the minimum element."""
        min_node = self.heap.mini()
        self.assertEqual(min_node.key, 5)

    def test_extractmin(self):
        """Test extracting the minimum element and maintaining heap properties."""
        min_key = self.heap.extractmin()
        self.assertEqual(min_key, 5)
        self.assertNotEqual(self.heap.mini().key, 5)  # New min should be different
        self.assertEqual(self.heap.mini().key, 10)

    def test_insert(self):
        """Test inserting a new element into the heap."""
        self.heap.insert(Node(2))  # insert a new minimum
        self.assertEqual(self.heap.mini().key, 2)

    def test_decreasekey(self):
        """Test decreasing the key of a node."""
        target_node = self.nodes[1]  # Node with key 20
        self.heap.decreasekey(target_node, 1)  # Decrease its key to 1
        self.assertEqual(self.heap.mini().key, 1)  # The new minimum should be the decreased key

    def test_merge(self):
        """Test merging two leftist heaps."""
        nodes2 = [Node(8), Node(30)]
        heap2 = LeftHeap(nodes2)

        merged_root = merge(self.heap.root, heap2.root)
        merged_heap = LeftHeap([])  # Create a new heap
        merged_heap.root = merged_root

        self.assertEqual(merged_heap.mini().key, 5)  # Min key from the merged heap should be from the smallest heap
        self.assertEqual(merged_heap.root.key, 5)  # Root should be the smallest node

    def test_merge_empty(self):
        """Test merging a heap with an empty heap."""
        empty_heap = LeftHeap([])
        merged_root = merge(self.heap.root, empty_heap.root)
        self.assertEqual(merged_root, self.heap.root)  # Merging with an empty heap should not change the original

    def test_insert_into_empty_heap(self):
        """Test inserting into an empty heap."""
        empty_heap = LeftHeap([])
        empty_heap.insert(Node(10))
        self.assertEqual(empty_heap.mini().key, 10)

    def test_extractmin_on_empty_heap(self):
        """Test extracting min from an empty heap."""
        empty_heap = LeftHeap([])
        min_node = empty_heap.extractmin()
        self.assertIsNone(min_node)  # Should return None for empty heap

    def test_decreasekey_on_root(self):
        """Test decreasing the key of the root."""
        self.heap.decreasekey(self.heap.root, 1)  # Root key decreased to 1
        self.assertEqual(self.heap.mini().key, 1)

    def test_decreasekey_to_existing_key(self):
        """Test decreasing a key to an already existing key."""
        target_node = self.nodes[1]  # Node with key 20
        self.heap.decreasekey(target_node, 10)  # Decrease key to an existing key
        self.assertEqual(self.heap.mini().key, 5)  # Minimum remains the same

    def test_merge_two_empty_heaps(self):
        """Test merging two empty heaps."""
        empty_heap1 = LeftHeap([])
        empty_heap2 = LeftHeap([])

        merged_root = merge(empty_heap1.root, empty_heap2.root)
        self.assertIsNone(merged_root)  # Result should be None for two empty heaps


if __name__ == "__main__":
    unittest.main()
