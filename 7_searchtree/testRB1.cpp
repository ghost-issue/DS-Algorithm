// AI test?
#include <iostream>
#include <cassert>
#include "RedBlack.h" // Include your Red-Black Tree implementation header

void testInsertSingleNode() {
    RedBlack<int> rbt;
    rbt.Insert(10, 100);

    // Check root properties
    Node<int>* root = rbt.Root();
    assert(root != nullptr);
    assert(root->key == 10);
    assert(root->data == 100);
    assert(root->color == false); // Root must be black

    std::cout << "testInsertSingleNode passed.\n";
}

void testInsertMultipleNodes() {
    RedBlack<int> rbt;
    rbt.Insert(10, 100);
    rbt.Insert(20, 200);
    rbt.Insert(15, 150);

    // Check Red-Black properties
    Node<int>* root = rbt.Root();
    assert(root != nullptr);
    assert(root->color == false); // Root must be black

    Node<int>* leftChild = root->left;
    Node<int>* rightChild = root->right;

    assert(leftChild != nullptr);
    assert(rightChild != nullptr);

    assert(leftChild->color == true || rightChild->color == true); // At least one child must be red

    std::cout << "testInsertMultipleNodes passed.\n";
}

void testInsertRebalance() {
    RedBlack<int> rbt;
    rbt.Insert(30, 300);
    rbt.Insert(20, 200);
    rbt.Insert(10, 100); // Triggers left-left case (rotation)

    // Ensure root is black and balanced
    Node<int>* root = rbt.Root();
    assert(root->key == 20);
    assert(root->color == false);

    Node<int>* leftChild = root->left;
    Node<int>* rightChild = root->right;

    assert(leftChild != nullptr && leftChild->key == 10 && leftChild->color == true);
    assert(rightChild != nullptr && rightChild->key == 30 && rightChild->color == true);

    std::cout << "testInsertRebalance passed.\n";
}

void testDeleteLeafNode() {
    RedBlack<int> rbt;
    rbt.Insert(10, 100);
    rbt.Insert(20, 200);

    rbt.Delete(20);

    Node<int>* root = rbt.Root();
    assert(root != nullptr);
    assert(root->key == 10);
    assert(root->color == false);

    assert(root->left == nullptr && root->right == nullptr); // Ensure no children

    std::cout << "testDeleteLeafNode passed.\n";
}

void testDeleteInternalNode() {
    RedBlack<int> rbt;
    rbt.Insert(10, 100);
    rbt.Insert(20, 200);
    rbt.Insert(15, 150);

    rbt.Delete(20);

    Node<int>* root = rbt.Root();
    assert(root != nullptr);
    assert(root->key == 15);

    // Check rebalancing
    Node<int>* leftChild = root->left;
    assert(leftChild != nullptr);
    assert(leftChild->key == 10);
    assert(leftChild->color == true);

    std::cout << "testDeleteInternalNode passed.\n";
}

void testDeleteRebalance() {
    RedBlack<int> rbt;
    rbt.Insert(40, 400);
    rbt.Insert(20, 200);
    rbt.Insert(60, 600);
    rbt.Insert(10, 100);
    rbt.Insert(30, 300);

    rbt.Delete(60); // Trigger rebalancing

    Node<int>* root = rbt.Root();
    assert(root->color == false);

    Node<int>* leftChild = root->left;
    Node<int>* rightChild = root->right;

    assert(leftChild != nullptr && leftChild->color == false);
    assert(rightChild != nullptr && rightChild->color == false);

    std::cout << "testDeleteRebalance passed.\n";
}

void testDeleteRoot() {
    RedBlack<int> rbt;
    rbt.Insert(10, 100);
    rbt.Delete(10);

    assert(rbt.Root() == nullptr); // Tree should be empty

    std::cout << "testDeleteRoot passed.\n";
}

int main() {
    testInsertSingleNode();
    testInsertMultipleNodes();
    testInsertRebalance();
    testDeleteLeafNode();
    testDeleteInternalNode();
    testDeleteRebalance();
    testDeleteRoot();

    std::cout << "All tests passed.\n";
    return 0;
}

