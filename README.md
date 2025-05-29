# 資料結構與算法 筆記 
> Code written by C, C++(17) and python 3.10
## Sequential vs. Concurrent(Software) + Serial vs. Parallel(Hardware)
![](/img/process_circuit.png)

- 設計程式與設計電路是相似的(圖中的x跟y都是實數軸)

> [Serial vs Parallel, Sequential vs Concurrent](https://s1l3n0.blogspot.com/2013/04/serial-vs-parallel-sequential-vs.html)
## Contents
- [簡介(Intro)](#Introduction)
- [算法(Algorithm)](#Algorithm)
- [序列(List)](#List)
- [堆疊(Stack)和隊列(Queue)](#Stack-and-Queue)
- [樹(Tree)](#Tree)
- [圖(Graph)](#Graph)
- [搜索樹(Searching Tree)](#Searching-Tree)
- [表(Table)](#Table)
- [優先級隊列(Priority Queue)](#Priority-Queue)
    - [堆(Heap) *](#Heap-vs-Heap)
- [字符串(String)](#String)
- [排序(Sorting)](#Sorting)
- [Reference](#Reference)
## Introduction
資料類型(**ADT**, Abstract Data Type)是構成資料結構(**Data structure**)的Interface

- 存在著**最小不可分割的抽象類型**，像是int, float, char(這就像是化學中的原子)
- 由上述**抽象原子類型組成各種資料結構**，像是array(int), array(float), string(char), linked list...等(這就像是化學中的原子構成的元素)
- 再把它經過更高的抽象成所謂的**物件(object)**，像是dog1的物件
```c
//example dog1
struct Dog{
    name(char*):"John Wick'dog"
    age(int):4
    size(char*):"small"
}
```
再從**物件概念結合了method(function)和物件間的傳遞**，就形成了物件導向(Object Orient)的概念。

**資料結構**分成兩種方面：
1. **邏輯結構**(**problem space**, ex:bussiness(業務需求)) 
    - set
    - linear
    - tree
    - graph
    - table
2. **物理結構**(**solution space**, ex:computer(電腦資料儲存方式))
    - array(連續的記憶體區塊)
    - linked list(鏈結資料結構)

------

### little object in C++ *
```C++
int test(){
    obj obj1;
    obj *obj2 = new obj();
}
```

- Memory Allocation:
    - obj1 : **stack** allocation(**Automatic** by function)
    - obj2 : **heap** allocation(**Dynamic** by manually)

- Lifetime:
    - obj1 : If it goes **out of function scope**(test()), object is destroyed
    - obj2 : Object is destroyed by **delete obj2**(manually), if you forget delete, it results in a **memory leak**

#### Polymorphism: it only work with `pointer` or `reference` to a object
```C++
template <typename T>
class foo{ // base class
    private:
        int a;
        T ...;
    public:
        foo(int a) : a(a){};
        virtual int product(int b){
            return a*b;
        }
};

template <typename T>
class bar : public bar{ // derived class
    public:
        int product(int b) override {
            if b == 0
                return 0;
            else if b == 1
                return this->a;
            else
                return this->a + product(--b);
        }
}

int main(){
    foo abc = new bar(3);

    bar.product(2); // bar's method
}

/*
 * If it is "template" derived class(bar), it must use "this->" or "foo<T>::" to access foo.
 *
 * Using override, you must use both keyword(virtual and override) in base and derived class.
 *
 * If derived class doesn't override the virtual method, it will keep same as base method.
 */
```

> [See Splay Tree and BST](/7_searchtree/)
------

### Recursive Call *
- 廣義上 **loop(goto) == recursion function**
- 不管多複雜的遞歸最終都可以在實體機器上執行
- Recursive **base case** is equal to **loop Invariant.**

> [Hanoi Tower](/2_introalg/Hanoi.cpp)
> 
> [reverse array](/2_introalg/reversearray_recursive.cpp)
> 
> [reverse array(goto)](/2_introalg/reversearray_goto.cpp)
> 
> [fact_TR](/2_introalg/fact.cpp)
> 
> [fib_TR](/2_introalg/fib_TR.cpp)
#### Recursive methods
- **分而治之(divide-and-conquer)**: 把問題分成`n/c`的規模, `(n/c)/c` 依此類推
- **減而治之(decrease-and-conquer)**: 把問題分成`n-c`的規模, `(n-c)-c` 依此類推

> c: constant, 某個常數值
#### How to think of recursive problem? *
1. Provide many **examples**(as simple as possible)
2. Provide more and more, and find out the relation
3. Construct **recursive call**
4. Construct **recursive case**
5. Construct **base case(s)**
#### Recursive Analysis(分析算法正確性及時間複雜度)
- **遞歸跟蹤(recursion trace)**: 畫圖推導
- **遞歸方程式(recurrence equation)**: 公式推導(fib(n) = fib(n-1) + fib(n-2), ...)

#### Recursive Algorithm 優化策略 *
```
// 所謂的空間換時間
借助一定量的輔助空間,在各子問題求解之後,及時記錄下其對應的解答
```
- **memoization**: 調閱已有的答案記錄
- **dynamic programming(DP)**: 自頂向下(recursive case -> base case) 轉為 自底像上(base case -> recursive case) 推出各個子問題直到原問題的解出現
#### 尾遞歸tail recursion: based on tail call *
- **Tail Call**: 在函數的最後是**function call**
- **Tail Recursion**: 
    - **Tail Call**自身函數
    - 若**遞歸呼叫(Recursive Call)**在遞迴實例中恰好以**最後一步操作的形式出現**,則稱作**尾遞歸(tail recursion)**
    - **Tail Recursion把所需的stack空間轉移到了Closure當中(如果compiler支持TCO, 且該語言使用call stack)**

- **Proper Tail Call**(**PTC**):
    - 也有人叫它**Proper Tail Recursion/PTR**, 但是會跟tail recursion搞混, 因為**PTR**並沒有一定是**recursion**
    - **不是 TCO(tail call optimization)** ，因為它是一種**保證**，而不是**最佳化**。 
    - **思維定勢1**: 但凡function call就得push/pop stack frame ，這其實是毫無道理的實現細節，因為function call根本是語法上的東西，是不是會對應運行時狀態改變的動作這點都不確定，更別說對應到具體什麼操作了。
    - **思維定勢2**: 1980 年代初期對「function call一定對效能有害」的迷信也是類似的大腦短路混淆function call這種抽象機制和它在典型本機語言中的實現的結果——這個假象後來被 Scheme Compiler打破。現在的用戶來看這可能顯然很蠢：連內聯都想像不出來？(不現在也有些人覺得function call對效能有害)

    > [Lua: Proper Tail Calls](https://www.lua.org/pil/6.3.html)

    > [pl-doc: PTC](https://github.com/FrankHB/pl-docs/blob/master/zh-CN/why-i-dislike-apple.md#54-safari)

    > [wiki c2: PTR](https://wiki.c2.com/?ProperTailRecursion)

    > [Why Object-Oriented Languages Need Tail Calls, Guy Steele](https://www.eighty-twenty.org/2011/10/01/oo-tail-calls)

- **Tail Call Optimization(Elimination)**: 優化Tail Call，來達到**節省stack(call) frame數量**
    > [python之父：搞不清**TCO**跟**PTR**](https://neopythonic.blogspot.com/2009/04/final-words-on-tail-calls.html)

    > [wiki c2: TCO](https://wiki.c2.com/?TailCallOptimization)


- **Why Proper Tail Recursion? \***
    - functional programming 當中並沒有for, while, loop...，但是太多recursion call會導致**stack overflow**
        - (前提是這個fp語言使用call stack)
    - **tail recursion + TCO(如果有使用call stack) == loop(imperative programming)**
    - 上述在深入分析就是**重複修改arguments** 對應 **loop variant** 
        - `for(int i = 0; i < 10; i++); // i 就是variant`
        - `fact(n-1, n * ans); // n 就是variant`
    - 不變條件就是**base case** 對應 **loop Invariant**

```C++
// 前提:支持TCO的Compiler
void test1(){
    int a = 1;
    int b = 2;
    test2(b); // tail call
}

void test2(n){
    int k = 3;
    test2(n-1); // tail recursive
}
// tail recursive is tail call
// 
// tail call elimination: local variable不被需要就可以讓被tail call的function(test2)覆蓋使用
// 改變stack frame + jmp == TCO


// asm
// test1
// push ebx
// ...
// add esp 10H
// ...
// call test2 <- 被 jump test2 取代
//
// sub esp 10H
// pop ebx

// test2
// push ebx <- elimination
// ...
// add esp 10H <- elimination (可能增加同一個stack frame(test1)的空間)
// ...
//
// sub esp 10H <- elimination
// pop ebx <- elimination
```
> [tail recursion and continuation](http://blog.zhaojie.me/2009/03/tail-recursion-and-continuation.html)
>
> [tail recursion elimination](http://blog.zhaojie.me/2009/04/tail-recursion-explanation.html)
### 回溯Back Tracking
**DFS就是最典型的back tracking**
- [n-Queen(undone)](/2_introalg/nqueen.cpp): **回溯back tracking** + **剪枝pruning**
### Greedy Algorithm vs Dynamic Programming *
|Name | Greedy Algorithm | Dynamic Programming |
|--|--|--|
|Descript |**迭代的取得局部最佳的解，並希望最終可以得到全局最佳解(通常只能接近)**| **** |
|前置條件 | **Optimal substructures** | **Optimal substructures** and **Overlapping subproblems** |
|**Back Tracking** | No | Yes|
|Complexity | Simpler and faster to implement | May be more complex and slower to implement |
|Examples |[CoinChange](/2_introalg/coinchange.cpp), [Huffman Coding](), MST, [fractional Knapsack Problem](/2_introalg/fkp.py) [Maximum Flow](/2_introalg/maxflow.py), Dijkstra Algorithm[(goto Graph)](#Graph) | Bellman-Ford algorithm, Floyd-Warshall algorithm[(goto Graph)](#Graph) |

**Greedy Algorithm 是一種弱化版的DP\***

> [Greedy Algorithm vs DP](https://www.geeksforgeeks.org/greedy-approach-vs-dynamic-programming/)
## Algorithm
### 什麼是算法？
**找到問題的規律,提取出通用性方法，讓它可以被機械式執行, 這個通用性方法就稱為算法。**

#### 通常把算法分成幾大類 *
- **Recursion**
- **Greedy Algorithm**
- **Dynamic Programming(包含Backtracking)**
- **Graph**
- **NP-Problem**
### 算法的特性
- **輸入(input)**:0~無窮輸入
- **輸出(output)**:1~無窮輸出(0個輸出是要解決什麼問題)
- **有窮性(finiteness)**:任何算法都應該在有限的步驟下結束
- **確定性**:分解的小步驟都可以確定其正確，即相同輸入不會有分歧的輸出(f:a -> b)
- **可行性**:可以把問題分解成電腦支持的基本操作
### 算法的要求(Low -> High)
- **正確性(correctness)**:輸出還應該能夠始終輸出符合問題的輸出
- **可讀性(readable)**:程式簡潔易讀
- **健壯性(robustness)**:在極端的輸入情況下，異常處理能力。
- **高效率(performance)**:滿足時間效率和空間儲存
### 算法分析方法
- **Big-O**:最壞情況 *
- **Big-theta**:普遍情況 *
- **Big-Omega**:最佳情況
### 漸近線分析的重點 *
- **省略了係數**，因為太依賴系統
- **省略了低階變數**，因為輸入規模很大可以可以忽略它
## List
### array vs vector vs list *
- **array**: 排序僅參照記憶體上的順序(連續的記憶體)
- **vector**: Dynamic Array + 邏輯上的順序(1,2,3.. a,b,c...)
- **list**: 往前或是往後訪問單一節點，不需像array一樣需要連續的記憶體。
### 實現各種List方法
- [Dynamic arrays](/3_list/ArrayList.h)
- [Vector](/3_list/Vector.h): based on **Dynamic Arrays**
- [Singly Linked list](/3_list/LinkedList.cpp) 
  - **base case**: nullptr
- [Circularly Linked list](/3_list/CircularLinkedlist.cpp)
  - **base case**: head
- [Circularly Linked list(C)](/3_list/CircularList.c)
  - [makefile](/3_list/makefile)
  - **base case**: head
  - **No Core dumped**
- [Doubly Circular Linked list](/3_list/DoubleCircular.cpp)
  - **base case**: head

> [fix core dumped(memory leak)? with valgrind](https://github.com/search?q=repo%3AITILLI%2FDS-Algorithm+memory+leak&type=commits)

------

> 畫出圖形較好理解。*
>
> 新增node到List: 先讓node指向list, 再調整list內部指向
>
> 從List刪除node: 先調整好list內部指向，再刪除node

### LinkedList ADT
```C++
// generic
template <typename T>
class Node {
    public:
        T data;
        Node<T> *next;
        //constructor
};

template <typename T>
class LinkedList {
    private:
        Node<T> *first;
    public:
        //constructor
        bool isEmpty();
        bool isFull(); //Only for Array List
        void PrintList();
        void PushFront(T elem);
        void PushBack(T elem);
        T PopFront();
        T PopBack();
        void Delete(T elem);
        void Clear();
        void Append(LinkedList *ls);
        void Reverse(); //Not require in Doubly Linked List
        ...
};
```
## Stack and Queue
### Stack: LIFO(Last In, First Out)
#### 實現stack的方法
- [Stack(LinkedList)](/4_stack_queue/stack.cpp)
  - **base case**: top
- Stack(Dynamic Array)
#### ADT
```C++
template <typename T>
class Stack {
    private:
        // Node
        struct Node{
            T data;
            Node *next;

            Node() : data(0), next(nullptr){};
            Node(T a) : data(a), next(nullptr){};
        };

        Node *top;
        int size;
    public:
        //constructor
        //destructor
        bool isEmpty();
        void PrintStack();
        void Push(T elem);
        T Pop();
        void Clear();        
        ...
};
```
------

### Queue: FIFO(First In, First Out)
#### Queue實作
- [Queue(LinkedList)](/4_stack_queue/queue.cpp)
  - **base case**: first
- Queue(Dynamic Array)
#### ADT
```C++
template <typename T>
class Queue {
    private:
        // Node
        struct Node{
            T data;
            Node *next;

            Node() : data(0), next(nullptr){};
            Node(T a) : data(a), next(nullptr){};
        };

        Node *first;
        Node *last;
    public:
        //constructor
        //destructor
        bool isEmpty();
        int getLength();
        T getHead();
        void PrintQueue();
        void EnQueue(T elem);
        T DeQueue();
        void Clear();        
        ...
};
```
## Tree
### 實作
- [Binary Tree](/5_tree/BinaryTree.h)
- [VLR, LVR, LRV -> Binary Tree](/5_tree/ConstructTree.cpp)
    - **You Can not construct tree without inorder**
    - VLR(Preorder) and LRV(Postorder) only work at **Full Binary Tree**
    - ex: VLR(AB), LRV(BA), Levelorder(AB)?

    > [If you are given 2 traversal sequences, can you construct the binary tree?](https://request.geeksforgeeks.org/?p=657/)
- [Prefix-free codes(prefix codes)](/5_tree/PFC.py)
- [Huffman Codes](/5_tree/): based on **prefix-free codes** and **min-queue(出現頻率:小 -> 大)**
    - 規則: 左子樹0 右子樹1
    - 每次從queue中pop出兩個頻率小的字，組合成一個成一個樹，且把root設成加總值，最後再把這顆樹跟節點放入min-queue中
    - ex: min-queue: 3, 5, 9, 11
        ```
            8
          3   5

          min-queue: 8, 9, 11
            17
          8   9

          min-queue: 11, 17
            28
          11  17


          ## final
                -
              11  -
                 -  9
                3 5

        11: '0', 3: '100', 5: '101', 9: '11'
        ```
### Complete Binary Tree vs Full Binary Tree vs Perfect Binary Tree
- **Complete Binary Tree**:
    - **Levelorder Sequence**
- **Full Binary Tree**:
    - Each **internal node** has 2 children, except leaves
    - Each node has 2 or 0 child(ren)
- **Perfect Binary Tree**:
    - **height** = `log2(n+1) - 1`, n is number of nodes
    - **nodes** = `2^(h+1) - 1`, h is height
    - **nodes** = `l + (l-1)`, **l** is number of leaves and **(l-1)** is number of internal nodes
- **彼此的關係**:
    - **Perfect Binary Tree** is both of Full Binary Tree and Complete Binary Tree
    - full binary tree + complete binary tree 不一定是 perfect binary tree
    - full binary tree 不一定是 complete binary tree，反過來也一樣

> [Binary Tree](https://web.ntnu.edu.tw/~algo/BinaryTree.html)

> [Complete vs Full vs Perfect](https://web.ntnu.edu.tw/~algo/BinaryTree.html)
### Binary Tree ADT
```C++
class Node {
  public:
    Node *parent;
    Node *left;
    Node *right;
    char data;

    Node() : parent(nullptr), left(nullptr), right(nullptr), data('0'){};
    Node(char s) : parent(nullptr), left(nullptr), right(nullptr), data(s){};

    friend class Tree; // Can't use with Template, loss<T>
};

class Tree {
  private:
    Node *root;

  public:
    Tree() : root(nullptr){};
    Tree(Node *a) : root(a){};
    Tree(const char *str) {
        stringstream ss;
        ss << str;

        root = new Node;
        ss >> root->data;

        LevelorderConstruct(ss);
    }

    void LevelorderConstruct(stringstream &ss);
    void InsertLevelorder(char data);

    bool isEmpty() { return root == nullptr; };
    Node *Root() { return root; };
    void Preorder(Node *current);  // VLR
    void Inorder(Node *current);   // LVR
    void Postorder(Node *current); // LRV
    void Levelorder();             // level0->leveln, left->right
};
```
## Graph
### 分類
- [Breadth-First Search(BFS)](/6_graph/BFS.py): based on **Queue \***
- Depth-First Search(DFS)[Iterative](/6_graph/DFS_Iter.py), [Recursive](/6_graph/DFS_Rec.py): based on **Stack \***
### Connected Component(CC)
- [UCC(BFS version)](/6_graph/UCC_BFS.py)
- [UCC(DFS version)](/6_graph/UCC_DFS.py)
- DAG(TopoSort)[version A](/6_graph/TopoSort_DFS_A.py), [version B](/6_graph/TopoSort_DFS.py): based on **DFS**
- [Strongly Connected Component(SCC)](/6_graph/SCC_DFS.py): based on **DFS** and **2 times TopoSort**(exist only 1 time algorithms)
### Minimum Spanning Tree(MST): based on Greedy Algorithm
- [Kruskal's Algorithm](/6_graph/)
- [Prim's Algorithm](/6_graph/)
- [Prim's Algorithm(Min-Heap version)](/6_graph/)
### Single-Source Shortest Path
- [Bellman-Ford Algorithm](/6_graph/)
- [Dijkstra's Algorithm(Queue version)](/6_graph/Dijkstra.py): based on **BFS**
- [Dijkstra's Algorithm(Heap version)](/6_graph/Dijkstra_heap.py): based on **BFS**
- [DAG(TopoSort)](/6_graph/): based on **DFS**
### All-Pairs Shortest Path
- [Floyd-Warshall Algorithm](/6_graph/)
## Searching Tree
### 實現
- [Binary Search Tree(BST)](/7_searchtree/BST.h)
- **Balanced Binary Search Tree(BBST)**
    - [AVL Tree](/7_searchtree/AVL.h)
        - Rotate methods:
            - **2+3 Tree** structure {T0, p, T1, c, T2} (少了雙旋轉，會導致些微的不平衡)
            - **3+4 Tree** structure {T0, a, T1, b, T2, c, T3}
        - Balanced: **height**
        - Balanced factor: `balFac(current) = height(current->left) - height(current->right)`
            - avlBalanced: `-2 < balFac(current) < 2`
    - [Splay Tree](/7_searchtree/Splay.h)
        - Splay(node):**把node升到root**
            - **雙層Splay**:與3+4 Tree類似，**不一樣的地方就是Splay Tree收縮是為了把c節點帶到最上層，而AVL是為了平衡**
            - **單層Splay**:與2+3 Tree一樣
        - Balanced: **Data locality**
            - 剛被訪問的資料可能會被再次訪問
            - 將被訪問的資料可能跟前不久訪問的資料很接近
        - Balanced factor: **搜索，插入，刪除的節點與節點附近的節點, 都會被往上移到root附近**
    - [Red-Black Tree](/7_searchtree/RedBlack.h)
        - Red-Black Tree:放寬AVL的avlBalanced標準為**左右子樹不相差兩倍**，**紅黑樹等價4階B Tree**
            - **把null都視為leaf**
            - **root和leaves都始終是黑色**
            - **如果node為紅色，則它的子節點必為黑色**(p->q)，這也意味著**如果子節點為紅色，則父節點必為黑色**(not(q)->not(p))
            - 所有leaf到root的**black depth**都一樣
        - Balanced: **black height**

    - [k-d Tree(undo)](/7_searchtree/kdTree.h): based on **binary tree** and **每一層x, y, z切換比對**
        - [kd-tree nearest neighbor](https://www.youtube.com/watch?v=Glp7THUpGow)
        - [kd-trees](https://www.youtube.com/watch?v=BK5x7IUTIyU)

    - ![](/img/kd.png)
    - ![](/img/kd1.png)

-----
- **multi-way search tree**: 基於記憶體訪問速度比硬碟速度快上5~6個數量級，**儘可能少訪問硬碟**，可以有效降低時間成本。
    - 結構為把**k** layers的Binary Tree節點結合成**大節點**
    - 提供一次訪問(大)節點，即可獲取到連續資料。例如2層結合成四路(4 children)的大節點，3層結合成八路(8 children)的大節點... **k層**結合成**2^k階的大節點**
    - **m階B Tree代表著一個大節點最多可以有m個sub-tree**

    > 前提是資料量大到記憶體放不下，且會頻繁的訪問硬碟的前提下

    > ps: 這裡的 `路` `階` 都代表一個節點帶有多少children

- [B-Tree](/7_searchtree/BTree.h): Based on **multi-way search tree**
    - BTree: 
        - **internal nodes 不會有子節點是null，只有leaves(external nodes)才會是子節點皆為null**
        - 只有root的樹的成長方向是由下往上，當Insert到超出大節點的容量，就會向上建立新root
    - Balanced: **扁平化分支**，降低層數，並且限制除了root以外的**節點的child(分支)數量的下限(m//2, m)**，像是3階樹又稱為(2, 3)樹， 8階樹又稱為(4, 8)樹...
- [B+Tree](/7_searchtree/BpTree.py): **A variant of B Tree**
    - B+Tree:
        - **所有key和value都放置在leaves上，且internal nodes只放置key**(B Tree是node帶有key跟value，且不會像B+Tree出現重複的key值)
        - 每一個leaf node都帶有**next指針**指向下一個leaf
        - 依照B+Tree的特性可以分成兩種實現(**跟internal node的key值配對的value要放在哪裡？**):
            - **key值為其左子樹的最大值**
            - **key值為其右子樹的最小值(範例是這一種)**
    - Pros
        - 可以更好地使用連續資料(leaf2->leaf3->leaf4...)，像是硬碟跟file system
        - 搜尋時間固定(資料都在葉子上)

    > B*Tree: **A variant of B+Tree**
    >   - B*Tree: 連internal nodes(except root)也帶有next指針指向下一個leaf
    >
    >   - **Pros**: 下限上升到(2//3)*m，node的重複利用律提高，減少創造新node
### Rules*

`root` **>** `left child`

`root` **<** `right child`

> inference: `left child` **<** `right child`

> inference: `root` **<** `each node of the right subtree`

> inference: `root` **>** `each node of the left subtree`
### Height and Depth?
簡單來說**Height**是**從leaf往root計算edge數**，**Depth**則是**從root往leaf計算edge數**

- leaf是高度為0
- root是深度為0

> Red Black Tree 有特殊的 **Black Height** 跟 **Black Depth**
### 為何需要平衡？*
因為一顆樹的高度(深度)跨度**log(n)** ~ **n-1**，所以當**n很大**的時候會有很大的影響(反之n規模不大，就不用特地實現平衡樹，BST就夠用了)。

> n是節點的數量
### BST ADT [(rewrited)](https://github.com/search?q=repo%3AITILLI%2FDS-Algorithm+rewrite&type=commits)
```C++
// define
template <typename T> class AVL;
template <typename T> class RedBlack;
template <typename T> class Splay;

enum{
    _black = false,
    _red = true,
};

template <typename T> 
struct Node {
    Node *parent;
    Node *left;
    Node *right;
    int key;
    int size; // node size = left subtree size + right subtree size + 1
    int height; // node height(edges) = 1 + max(left child height, right child height)
    T data;
    bool color; // _black: false, _red: true

    // 1 node: default size = 1, default height = 0(no edges), default color = _red
    // 0 node: default size = 0, default height = -1, default color = _black
    Node(int key, T data, int size = 1, int height = 0, bool color = _red)
        : parent(nullptr), left(nullptr), right(nullptr), key(key), size(size),
          height(height), data(data), color(color){};
};

template <typename T> 
class BST {
  protected:
    Node<T> *root;

    // type predicate
    bool isNode(Node<T> *node) { return (node != nullptr) ? true : false; }
    bool isRoot(Node<T> *node) { return isNode(node) ? (node->parent == nullptr) : false; }
    bool isLChild(Node<T> *node) { return !isRoot(node) && (node->parent->left == node); } // this node is left child of its parent?
    bool isRChild(Node<T> *node) { return !isRoot(node) && (node->parent->right == node); } // this node is right child of its parent?
    bool hasParent(Node<T> *node) { return !isRoot(node); }
    bool hasLChild(Node<T> *node) { return isNode(node->left); }
    bool hasRChild(Node<T> *node) { return isNode(node->right); }
    bool hasBothChild(Node<T> *node) { return hasLChild(node) && hasRChild(node); }
    int Height(Node<T> *node) { return (isNode(node)) ? node->height : -1; } // Height() exist, Because of "0 node's default height".
    int Size(Node<T> *node) { return (isNode(node)) ? node->size : 0; } // Size() exist, Because of "0 node's default size". (how about key and data?)
    void updateHeight(Node<T> *current){
        while (isNode(current)) {
            current->height =
                1 + max(Height(current->left), Height(current->right));
            current = current->parent;
        }
    }
    void updateSize(Node<T> *current){
        while(isNode(current)) {
            current->size =
                1 + Size(current->left) + Size(current->right);
            current = current->parent;
        }
    }
    void FromParentTo(Node<T> *child, Node<T> *node){ // clean code(rewrite) key point
        if(isNode(child)){
            if(isRoot(child)){
                root = node;
            } else{
                if(isLChild(child)){
                    child->parent->left = node;
                } else{
                    child->parent->right = node;
                }
            }
        } else{
            return;
        }
    }

  public:
    BST() : root(nullptr){};
    BST(Node<T> *a) : root(a){};
    BST(int key, T data){ root = new Node<T>(key, data); }

    bool isEmpty() { return root == nullptr; };
    Node<T>* Root() { return root; };
    void Preorder(Node<T> *current);  // VLR
    void Inorder(Node<T> *current);   // LVR, also sorting of BST
    void Postorder(Node<T> *current); // LRV
    void Levelorder();                // level0->leveln, left->right

    // BBST friend and derive class(with template)
    //friend class AVL<T>;
    //friend class RedBlack<T>;
    //friend class Splay<T>;

    // BST extensions
    Node<T>* Min(Node<T> *current);
    Node<T>* Max(Node<T> *current);
    Node<T>* Predecessor(int key);
    Node<T>* Successor(int key);
    Node<T>* Search(int key);
    virtual void Insert(int key, T data); // for override
    virtual bool Delete(int key); // for override
    //注意: DeleteAT會導致dangling pointer, 執行完DeleteAt要current=nullptr     *
    Node<T> *DeleteAt(Node<T> *current); // succ of deleted node
    //不需注意: 如果有樹中樹(使用了AttachAs), 刪除到小樹的root, 再使用小樹會造成core dumped
    void AttachAsLS(Node<T> *current, BST<T> *&subtree); // only * copy pointer value(address)
    void AttachAsRS(Node<T> *current, BST<T> *&subtree); // *& reference to pointer, can modify pointer itself
    virtual void Remove(Node<T> *current); // Remove subtree
    virtual BST<T> *secede(Node<T> *current); // Remove subtree and return a subtree
    Node<T> *Rank(Node<T> *current, int i = 0);

    // Balance feature
    Node<T> *RotateRight(Node<T> *current); // equal to 2+3 Tree
    Node<T> *RotateLeft(Node<T> *current);  // equal to 2+3 Tree
    Node<T> *Connect34(Node<T> *a, Node<T> *b, Node<T> *c, // 3+4 Tree, for RedBlack and AVL
                        Node<T> *T0, Node<T> *T1, Node<T> *T2, Node<T> *T3);
    Node<T> *Rotate34(Node<T> *c);
    /* Tree Sequence: {T0, a, T1, b, T2, c, T3}
     * T: subtree
     * g: grandparent, p: parent, c: child
     *
     *
     * g, p, c -> a, b, c
     * a, b, c: Node
     * 
     * (deleted and inserted x from child's node)
     * unbalanced:
     *    g(a)
     * T0      p(b)
     *      T1       c(c)   
     *            T2    T3
     * 
     * balanced:
     *         b
     *    a         c
     * T0   T1   T2   T3
     *
     *
     * return b;
     */

    Node<T> *Connect23(Node<T> *p, Node<T> *c,  // 2+3 Tree, equal to RotateRight and RotateLeft
                        Node<T> *T0, Node<T> *T1, Node<T> *T2);
    /* Tree Sequence: {T0, p, T1, c, T2}
     * T: subtree
     * p: parent, c: child
     *
     *
     * p, c: Node
     * 
     * (deleted and inserted x from child's node)
     * unbalanced:
     *    p
     * T0       c
     *      T1     T2
     * 
     * balanced(Rotate left):
     *         c
     *    p        T2
     * T0   T1
     *
     *
     * return c;
     */
};
```
### AVL ADT
```C++
template <typename T> 
class AVL : public BST<T> {
  protected:
    bool Balanced(Node<T> *x){ return this->Height(x->left) == this->Height(x->right); }
    int BalFac(Node<T> *x){ return this->Height(x->left) - this->Height(x->right); }
    bool avlBalanced(Node<T> *x){ return (-2 < BalFac(x)) && (BalFac(x) < 2); }
    Node<T> *tallerChild(Node<T> *x){
        if(BalFac(x) > 0){
            return x->left;
        } else if(BalFac(x) < 0){
            return x->right;
        } else{
            if(this->isLChild(x)){
                return x->left;
            } else{
                return x->right;
            }
        }
    }

  public:
    AVL() : BST<T>(){};
    AVL(Node<T> *a) : BST<T>(a){};
    AVL(int key, T data) : BST<T>(key, data){};

    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
    Node<T> *RotateAt(Node<T> *current); // depends on (RotateLeft and RotateRight) or 2+3 Tree
    void Remove(Node<T> *current) override; // Remove subtree (only work with 3+4 Tree, why?)
    BST<T> *Secede(Node<T> *current) override; // Remove subtree and return a subtree (only work with 3+4 Tree, why?)
};
};
```
### Splay ADT [(rewrited)](https://github.com/search?q=repo%3AITILLI%2FDS-Algorithm+rewrite&type=commits)
```C++
template <typename T> 
class Splay : public BST<T> {
  protected:
    Node<T> *splay(Node<T> *node);
    Node<T> *SearchIn(const int &key); // If searching failed, get previous node(not nullptr)
    void attachAsLChild(Node<T> *p, Node<T> *child){
        p->left = child;
        if(this->isNode(child)){
            child->parent = p;
        }
    }
    void attachAsRChild(Node<T> *p, Node<T> *child){
        p->right = child;
        if(this->isNode(child)){
            child->parent = p;
        }
    }

  public:
    // consturctor(Because of Secede() new Splay<T>())
    Splay() : BST<T>(){};
    Splay(Node<T> *a) : BST<T>(a){};
    Splay(int key, T data) : BST<T>(key, data){};

    Node<T> *SSearch(const int &key); //Splay Search, it can't override Search(), because it will affect Successor() and Predecessor()...
    BST<T> *Secede(Node<T> *current) override;
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
};
```
### RedBlack ADT
```C++
// color _black: false
//       _red: true
//
// height: black height
// null(black height): -1
// null to first red (black height): -1
// null to first black (black height): 0

template <typename T>
class RedBlack : public BST<T> {
    protected:
        bool Color(Node<T> *node){ return this->isNode(node) ? node->color : _black; }
        bool isBlack(Node<T> *node){ return node == nullptr || !Color(node); }
        bool isRed(Node<T> *node){ return Color(node); }
        bool BlackHeightUpdated(Node<T> *node){
            return ( this->Height(node->left) == this->Height(node->right) ) &&
                ( this->Height(node) == (isRed(node) ? this->Height(node->left) : this->Height(node->left) + 1) );
        }
        void updateHeight(Node<T> *node) override{
            if(this->isNode(node)){
                node->height = max(this->Height(node->left), this->Height(node->right));
                if(isBlack(node)){ // Height(null) is -1
                    (node->height)++;
                }
            }
        }
        Node<T> *getSibling(Node<T> *current){
            Node<T> *p = nullptr;
            if(this->isNode(current)){
                p = current->parent;
            }

            if(this->isLChild(current)){
                return p->right;
            } else if(this->isRChild(current)){
                return p->left;
            } else{
                cout << "No sibling!" << endl;
                return nullptr;
            }
        }
        Node<T> *getAnotherChild(Node<T> *p, Node<T> *c1){ // only working in special case
            if(this->isNode(p)){
                if(p->left == c1){
                    return p->right;
                } else{
                    return p->left;
                }
            }
            return nullptr;
        }
        void solveDoubleRed(Node<T> *); // like B Tree solveOverflow
        void solveDoubleBlack(Node<T> *); // like B Tree solveUnderflow
    public:
        RedBlack() : BST<T>(){};
        RedBlack(Node<T> *a) : BST<T>(a){ this->root->color = _black; };
        RedBlack(int key, T data) : BST<T>(key, data){ this->root->color = _black; };

        void Insert(const int &key, const T &data) override;
        bool Delete(const int &key) override;
};
```
### kd-Tree ADT
------
### B-Tree ADT
```C++
template <typename K, typename V=void>
struct BNode{
    BNode *parent;
    vector<K> key;
    vector<BNode *> child; // 數量是key + 1

    // B+Tree is tricky in C++
    //BNode *next;
    //map<K, V> pair; // map<K, void> is error

    BNode() : parent(nullptr){};
    BNode(K e, BNode *lchild=nullptr, BNode *rchild=nullptr, BNode *next=nullptr):
        parent(nullptr){
        key.insert(key.begin(), e);
        child.insert(child.begin(), rchild);
        child.insert(child.begin(), lchild);
        if(lchild != nullptr){ lchild->parent = this; }
        if(rchild != nullptr){ rchild->parent = this; }
    }
};

template <typename K>
class BTree{
    protected:
        BNode<K> *root;
        BNode<K> *prev; // search()最後訪問的非空節點, 同時也用在左右兄弟姐妹
        int size;
        int order; // B Kree layer
        void solveOverflow(BNode<K> *);
        void solveUnderflow(BNode<K> *);

        // type predicate
        bool isBNode(BNode<K> *node){ return node != nullptr; }
        bool hasParent(BNode<K> *node){ return isBNode(node) ? isBNode(node->parent) : false; }
        bool hasSibling(BNode<K> *node){
            if(hasParent(node)){
                for(auto sibling : node->parent->child){
                    if(isBNode(sibling) && sibling != node){
                        return true;
                    }
                }

                return false;
            } else{
                return false;
            }
        }
        bool hasLSibling(BNode<K> *node){
            if(hasSibling(node)){
                for(int i = 1; i < node->parent->child.size(); ++i){
                    if(node->parent->child[i] == node){
                        prev = node->parent->child[i-1]; // prev = left sibling
                        return true;
                    }
                }

                return false;
            } else{
                return false;
            }
        }
        bool hasRSibling(BNode<K> *node){
            if(hasSibling(node)){
                for(int i = 0; i < node->parent->child.size() - 1; ++i){
                    if(node->parent->child[i] == node){
                        prev = node->parent->child[i+1]; // prev = right sibling
                        return true;
                    }
                }

                return false;
            } else{
                return false;
            }
        }
        int isNChild(BNode<K> *node){
            if(hasParent(node)){
                for(int i = 0; i < node->parent->child.size(); ++i){
                    if(node->parent->child[i] == node){
                        return i;
                    }
                }

                cout << "it is werid!!" << endl;
                return -1;
            } else{
                cout << "it is root!!" << endl;
                return -1;
            }
        }
        int isNKey(BNode<K> *node,const K &key){
            if(isBNode(node)){
                for(int i = 0; i < node->key.size(); ++i){
                    if(node->key[i] == key){
                        return i;
                    }
                }
            }

            return -1;
        }
    public:
        BTree(int order=3) : size(0), order(order){ // 初始化預設3階B Kree，又稱為2-3樹，代表child的數量
            root = new BNode<K>();
            root->child.push_back(nullptr); // init: C KC KC KC
            prev = nullptr;
        };

        void Levelorder(); // level0->leveln, left->right

        const int Order() { return order; }
        const int Size() { return size; }
        BNode<K> *&Root() { return root; }
        bool isEmpty() { return size == 0; }
        BNode<K> *Min(BNode<K> *current);
        BNode<K> *Max(BNode<K> *current);
        BNode<K> *Search(const K &e);
        void Insert(const K &e);
        bool Delete(const K &e);
};
```
### B+Tree ADT (python) [rewrited?](https://github.com/search?q=repo%3AITILLI%2FDS-Algorithm+rewrite&type=commits)
```python
# why python?
# Because Inheritant is tricky between BTree and B+Tree.(C++ worse way)

# leaf has empty "self.keys"
# internal node has empty "self.pair"
class Node:
    # Again mutable, when [] {} as arguments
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

    def isLeaf(self, node): # necessary for B+Tree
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
    def solveOverflow(self, node):
    def solveUnderflow(self, node):
    def Min(self, node):
    def Max(self, node):
    def Sequence(self):
    def LevelorderKey(self):
    def Predecessor(self, node, key): # node: internal node
    def Successor(self, node, key): # node: internal node
    def Search(self, key):
    def Insert(self, key, value):
    def Delete(self, key):
```
## Table
### 實現
- [Hash Table(array+linear probing)](/8_table/HashTable.py)
- [Bloom Filter](/8_table/BloomFilter.py)
- [Skip List](/8_table/skiplist.py): based on **multi-level Quadlists**
    - **Quadlist**: 一般的linked list的node頂多只有prev和succ，**而Quadlist的node多出了above和below**
    - 同一個key的node的高度由機率來判定(類似丟硬幣)
### Hash Table結構
主要由**Hash function** 和 **Collision 處理**組成
- 處理Collision的方法:
    - **Chaining**: 讓每一個位置(slot)中維護一個linkedlist，形成一個個bucket
    - **Open Addressing**(通常適用於不需要Delete的情況)
        - **Linear probing**: 假如h(k1) = h(k2), k1已經在slot中，就讓h(k2)+1...依此類推
        - **Double hashing(Rehashing)**: 具有兩個hash function, 沒發生collision就把值放入h1(k), 當發生collision時，就讓值放入h1(k) + h2(k)(**再發生h1(k) + h2(k) + h2(k)...**)
### HashTable ADT
```C++
Template <typename T>
class HashTable{
    private:
        string array[];
    public:
        HashTable(string array[]) : array(array){};

        bool Lookup(T n);
        void Insert(T n);
        void Delete(T n); // 視情況判斷是否需要刪除功能
}
```
## Priority Queue
### Heap vs Heap
- 資料結構: `Heap == Priority Queue`
- Several authors began about 1975 to call **the pool of available memory** a **heap**. by Knuth
    - malloc(), new 分配一塊記憶體空間
    - free(), delete 取消分配一塊記憶體空間
### 實現(結構可以使用Binary Tree或是(通常)Array)
- **Binary Heap**(!= [Binomial Heap](https://zh.wikipedia.org/wiki/%E4%BA%8C%E9%A1%B9%E5%A0%86)): based on **概念上的Complete Binary Tree**
    - [Max-Heap](/9_priority_queue/MaxHeap.h)
        - root is max
    - [Min-Heap](/9_priority_queue/MinHeap.py)
        - root is mini
- **Mergeable Heap**: Binary Heap也是可以merge，不過是不斷的insert和extract
    - [Pairing Heap](/9_priority_queue/PairHeap.py): based on **Linked list of Linked list**
        - 不論是insert, 還是extract都是最後基於meld合併回Pairing Heap
    - [Leftist Heap(Binary Tree實現)](/9_priority_queue/LeftistHeap.py): based on **Unbalanced**
        - **null path length(npl)**: 與height相似(height(x)取左右最高者+1, npl則相反), `npl(x) = 1 + min(npl(x.left), npl(x.right))`
        - **Unbalanced factor**: `npl(x.left) >= npl(x.right)`
        - 結合上面兩個公式，得出每個節點都應該滿足此公式: `npl(x) = 1 + npl(x.right)`
        - 右節點的npl小，不代表高度就低於左節點
    - [Fibonacci Heap(undo)](/9_priority_queue/): based on **Binomial Heap**, **Doubly Circular Linked list**, **Fibonacci(max degree)** ...
        - [Great Explaination](https://www.youtube.com/watch?v=6JxvKfSV9Ns)

> 如使用Binary Tree會需要更多空間存放指針(因為Leftist Heap的特性，所以使用Binary Tree會比較簡單)。
>
> [time complexities of Heaps](https://en.wikipedia.org/wiki/Heap_(data_structure)#Comparison_of_theoretic_bounds_for_variants)
### BST 和 Heap 的差異？*
#### BST rules:

`root` **>** `left child`

`root` **<** `right child`

> inference: `left child` **<** `right child`

> inference: `root` **<** `each node of the right subtree`

> inference: `root` **>** `each node of the left subtree`
#### Heap rules:

`root` **<** `left child`

`root` **<** `right child`

> inference: `root` **<** `each node of the subtree`
#### 目標 *
- BST: **更複雜的目標，像是快速搜索...**
- Heap: **通常為了提供Min或是Max值為目的**
#### 那Heap也需要盡可能的保持平衡嗎？ *
- BST需要保持高度平衡，讓insert, delete, search來達到log(n)
- **Heap正好相反，反而需要維持不平衡，來提升效率？**
### Heap ADT
```python
def heapify(): # making list to heap
# heapify 2 ways:
# 1. O(nlog(n)): up to down <- min-heap
# 2. O(n): down to up <- min-heap
def min()
def heappop():
def heappush():
def decreasekey():
def meld(): # merge 2 heaps to 1 heap
```
## String
- [String](/10_string/String.c): based on **char\*** and **Dynamic Array(like Vector)**
    - [makefile](/10_string/makefile)
- [Longest Common Subsequence, LCS](/10_string/LCS.cpp)
### String-matching Algorithm
- [Naive(Brute Force)](/10_string/Naive.c)
- [Knuth–Morris–Pratt algorithm(KMP algorithm)](/10_string/KMP.c): based on **Longest Prefix suffix of substring**
    - [簡單易懂的KMP講解](https://www.youtube.com/watch?v=af1oqpnH1vA)
- [Boyer–Moore algorithm(BM algorithm)](/10_string/BM.c): based on **bad character of match** and **good suffix of substring**

> [time complexities of String-matching](https://en.wikipedia.org/wiki/String-searching_algorithm#Single-pattern_algorithms)
#### prefix(前綴) and suffix(後綴)*
- ex:
    - prefix of ABA: A, AB, ABA 
    - suffix of ABA: A, BA, ABA
- 上面這種稱為**trivial substring(trivial prefix/suffix)**
- 不包含原string的稱為**proper substring(proper prefix/suffix)**

> 在set theory 中 **subset** 也有相關的名稱，不包含原集合的稱為**proper subset**，反之稱為**improper subset**
### String ADT(C)
```C
typedef struct {
    size_t capacity;
    size_t length;
    char *ch; // end of struct, why?
} String;

enum str_detected {
    _kmp,
    _bm,
    _matchA,
    _matchB,
};

// features
void reserve(String *str);
String* CreateString(const char *ch);
void RemoveString(String **str);
char begin(String *str);
char end(String *str);
bool empty(String *str);
bool full(String *str);
size_t length(String *str);
void clear(String *str); 
void print(const String *str);
size_t find(const String *str, const char *ch, const int method); // match()
size_t find_char(const String *str, const char c);
void DoubleCapacity(String *str);
void insert(String *str, const size_t pos, char c);
void Delete(String *str, const char c);
void erase(String *str, size_t begin, size_t end); // [begin ,end)
void push_back(String *str, char c);
char pop_back(String *str);
void append(String *str1, char * ch2);
void appendString(String *str1, String *str2);
String* substr(String *str, size_t begin, size_t end); // [begin, begin+length)
void replace(String* str, size_t begin, size_t length, char *ch); // [begin, begin+length)
```
## Sorting
| Name | Code | Stable | Dependencies |
| ----------- | ----------- | ----------- | ----------- |
| Selection Sort | [python](/11_sort/SelectSort.py) | Yes ||
| Bubble Sort | [version A](/2_introalg/bubblesortA.cpp), [version B](/2_introalg/bubblesort_for.cpp) | Yes ||
| Insertion Sort | [python](/11_sort/InsertSort.py) | Yes | 
| Merge Sort | [python](/11_sort/MergeSort.py) | Yes | Recursive |
| Quick Sort | [python](/11_sort/QuickSort.py) [Syntactic sugar by python](/11_sort/QuickSort-clean.py) | No | Recursive and Probability |
| Heap Sort | [python](/11_sort/HeapSort.py) | No | Heap |

> [time complexities of Sorting](https://sortingalgos.miraheze.org/wiki/Sorting_algorithm)
### Stability
![](/img/Stability.png)

# Reference
- [數據結構3rd-鄧俊輝](https://dsa.cs.tsinghua.edu.cn/~deng/ds/dsacpp/)
- [演算法與資料結構](https://alrightchiu.github.io/SecondRound/mu-lu-yan-suan-fa-yu-zi-liao-jie-gou.html)
- [臺師大-演算法](https://web.ntnu.edu.tw/~algo/)
- [Algorithm illuminated, Some python programs](https://github.com/ITILLI/Algorithm-Illuminated)
- [Algorithm Visualizations](https://www.cs.usfca.edu/~galles/visualization/Algorithms.html)
- [OI Wiki/Data Structure](https://oi-wiki.org/ds/)
- [你所不知道的 C 語言-jserv](https://hackmd.io/@sysprog/c-programming): C語言必讀
- [Valgrind](https://valgrind.org): C/C++ 必備神器, 分析undefined, memory leak, profiler, data-race detection
- [Valgrind 介紹-jserv](https://hackmd.io/@sysprog/linux2023-lab0/%2F%40sysprog%2Flinux2023-lab0-b)
- [Big-O Cheat Sheet](https://www.bigocheatsheet.com)
- 大話資料結構-程杰
