# Min Heap(Array version)
# i: 0~n-1
# root: i
# left: 2i+1
# right: 2i+2 == 2 * (i + 1)
#
# Heap(Complete Binary Tree): 一次迴圈讓所有leaves都被定位
# structure: top to down
# BigO: nlog(n)
#
# In Complete Binary Tree Case:
# internal  leaves  nodes
# 0         1       1
# 1         1       2
# 1         2       3
# 2         2       4
# 2         3       5
# ...
def heapify(ls: list):
    n = len(ls)
    while n // 2 != 0:
        for i in range(0, n // 2):
            # left
            if ls[i] > ls[2 * i + 1]:
                ls[i], ls[2 * i + 1] = ls[2 * i + 1], ls[i]
            # right
            if (2 * i + 2) < n and ls[i] > ls[2 * i + 2]:  # even case
                ls[i], ls[2 * i + 2] = ls[2 * i + 2], ls[i]
        n = n // 2


# Heap Recursive
def heapifyR(ls: list):
    n = len(ls)

    if n == 1:
        return
    else:
        put_leaves_ready(ls)
        heapifyR(ls[: (n // 2)])


def put_leaves_ready(ls: list, i=0):
    n = len(ls)

    if i < (n // 2):
        return
    else:
        # left
        if ls[i] > ls[2 * i + 1]:
            ls[i], ls[2 * i + 1] = ls[2 * i + 1], ls[i]
        # right
        if (2 * i + 2) < n and ls[i] > ls[2 * i + 2]:  # even case
            ls[i], ls[2 * i + 2] = ls[2 * i + 2], ls[i]

        put_leaves_ready(ls, i + 1)


def lenValid(len: int, i: int):
    return -1 < i and i < len


def parent(i: int):
    return (i - 1) // 2


def lchild(i: int):
    return 2 * i + 1


def rchild(i: int):
    return 2 * (i + 1)


def lchildValid(len: int, i: int):
    return lenValid(len, lchild(i))


def rchildValid(len: int, i: int):
    return lenValid(len, rchild(i))


def smallerI(ls: list, i: int, j: int):  # smaller value's index
    return i if ls[i] < ls[j] else j


def tmpParent(ls: list, i: int):
    if rchildValid(len(ls), i):
        return smallerI(ls, smallerI(ls, i, lchild(i)), rchild(i))
    elif lchildValid(len(ls), i):
        return smallerI(ls, i, lchild(i))
    else:
        return i


def precolateDown(ls: list, i: int):
    while lenValid(len(ls), i):
        tmp = tmpParent(ls, i)

        if i == tmp:
            break
        else:
            ls[i], ls[tmp] = ls[tmp], ls[i]
            i = tmp


# heapify: down to top
# BigO: O(n)
def heapifyN(ls: list):
    i = len(ls) - 1

    while i > 0:
        top = parent(i)
        left = lchild(top)
        precolateDown(ls, top)

        i = left - 1


# find-min
def mini(ls: list):
    return ls[0]


# ExtractMin
# Heap(Complete Binary Tree): 一次迴圈讓所有leaves都被定位
# pop(0)後，把最大leaf(ls[-1])放到root,經過一次迴圈leaf就會被定位(log(n))
# 為什麼item會被定位？
# 因為item 會隨著index變動，而且last一定是leaf
def heappop(ls: list):
    f = ls.pop(0)
    # if len(ls) = 1, it will pop 2 times
    if len(ls) != 0:
        last = ls.pop(-1)
        heappush(ls, last)

    return f


# Insert
# insert(0, item)後，把item放到root,經過一次迴圈item就會被定位(log(n))
# 為什麼item會被定位？
# 因為item 會隨著index變動，所以可以確定item的最終位置(log(n))
def heappush(ls: list, item):
    ls.insert(0, item)

    i = 0
    n = len(ls)
    done = False
    while i < (n // 2) and not done:
        done = True
        # index bound
        if (2 * i + 2) < n:
            min_index = min(range(2 * i + 1, 2 * i + 3), key=lambda j: ls[j])
        else:
            min_index = 2 * i + 1

        if ls[i] > ls[min_index]:
            ls[i], ls[min_index] = ls[min_index], ls[i]
            i = min_index
            done = False


def HeapSort(ls: list):
    h = []
    for value in ls:
        heappush(h, value)

    return [heappop(h) for i in range(len(h))]


ls1 = [3, 2, 4, 5, 9, 2, 8, 6, 7, 3]
heapifyN(ls1)
heappush(ls1, 1)
print(ls1)
heappop(ls1)
print(ls1)
print(HeapSort(ls1))
