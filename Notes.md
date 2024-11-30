| Name | ez -> hard| notes |
| ----------- | ----------- | ----------- |
| List | - - ->| 萬事起頭難(特別是循環鏈表一直core dumped(C++?))，越過了，stack和Queue就簡單許多。再用C重寫了Circular Linked list瞭解到C的寫法(free(), memcpy, strcmp, malloc()...)
| Stack and Queue | ->| 過了List關卡之後就簡單了。
| Tree | - -> | 多了left, right, 跟parent要判斷如何運作, 還有如何construct tree by traverse。
| Graph | - - -> | 主要以BFS和DFS為搜索方式，還有判斷圖形是否互相連通(CC)。
| BST  | - - ->  | 從Binary Tree往下延伸，很難也學到很多(特別是Rotate和重寫)。
| BBST | - - - -> | Eval Hard(Rotate, height, splay, doublered, doubleblack, overflow, underflow...)。
| Table | - -> | 實現Table沒有很難，感覺實現hash算法(md5, sha1...)比較難。
| Heap | - - -> | 跟BST很像，滿有挑戰性，高階mergeable heap跟BBST稍微簡單一些。
| String | - - - -> | C++11後不支持const char *，所以改用C寫，體會到殘廢的_Generic和缺少template的困擾和用C如何寫OOP
| Sorting| - -> | MergeSort 和 QuickSort 比較困難，HeapSort用到Heap的特性來排序。

## 架構(大雜燴)
整篇架構主要由鄧老的數據結構為主, C++程式風格偏向資料結構與演算法，加上algorithm illuminated的python程式組成這個文檔跟程式
