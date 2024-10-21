#include "BST.h"
using namespace std;

template <typename T>
class RedBlack : public BST<T> {
    protected:
        void solveDoubleRed(Node<T> *current);
        void solveDoubleBlack(Node<T> *current);
        int updateHeight(Node<T> *current);
    public:
        void Insert(const int &key, const T &data) override;
        bool Delete(const int &key) override;
};
