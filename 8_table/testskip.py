import unittest
from skiplist import skiplist  # Assuming your skiplist implementation is in a file named skiplist.py

class Testskiplist(unittest.TestCase):

    def setUp(self):
        """Initialize a skiplist instance before each test."""
        self.skiplist = skiplist(4)  # Example height of 4

    def test_length_on_empty_list(self):
        """Test length of an empty skiplist."""
        self.assertEqual(self.skiplist.length(), 0)

    def test_put_and_length(self):
        """Test put method and verify the length."""
        self.skiplist.put(1, "one")
        self.skiplist.put(2, "two")
        self.skiplist.put(3, "three")
        self.assertEqual(self.skiplist.length(), 3)

    def test_get_existing_key(self):
        """Test retrieving a value for an existing key."""
        self.skiplist.put(1, "one")
        self.skiplist.put(2, "two")
        self.assertEqual(self.skiplist.get(1), "one")
        self.assertEqual(self.skiplist.get(2), "two")

    def test_get_non_existing_key(self):
        """Test retrieving a value for a non-existing key."""
        self.assertIsNone(self.skiplist.get(99))

    def test_skip_search_existing_key(self):
        """Test SkipSearch method for an existing key."""
        self.skiplist.put(1, "one")
        self.skiplist.put(2, "two")
        self.assertEqual(self.skiplist.SkipSearch(1).entry, [1, "one"])
        self.assertEqual(self.skiplist.SkipSearch(2).entry, [2, "two"])

    def test_skip_search_non_existing_key(self):
        """Test SkipSearch method for a non-existing key."""
        self.skiplist.put(1, "one")
        self.assertIsNone(self.skiplist.SkipSearch(99))

    def test_remove_existing_key(self):
        """Test removing an existing key and verify the length."""
        self.skiplist.put(1, "one")
        self.skiplist.put(2, "two")
        self.skiplist.remove(1)
        self.assertIsNone(self.skiplist.get(1))
        self.assertEqual(self.skiplist.length(), 1)

    def test_remove_non_existing_key(self):
        """Test removing a non-existing key does not affect the skiplist."""
        self.skiplist.put(1, "one")
        self.skiplist.put(2, "two")
        self.skiplist.remove(99)
        self.assertEqual(self.skiplist.length(), 2)

    def test_remove_from_empty_list(self):
        """Test removing from an empty skiplist."""
        self.skiplist.remove(1)  # Should not raise any error
        self.assertEqual(self.skiplist.length(), 0)

    def test_put_update_existing_key(self):
        """Test updating the value of an existing key."""
        self.skiplist.put(1, "one")
        self.skiplist.put(1, "uno")  # Update value
        self.assertEqual(self.skiplist.get(1), "uno")
        self.assertEqual(self.skiplist.length(), 1)

if __name__ == "__main__":
    unittest.main()
