import numpy as np


# python function call: pass by reference
# p_loc: pivot location
def QuickSort(Array: list, left=0, right=0):
    # isSorted
    if left >= right:
        return
    else:
        p_loc = ChoosePivot(left, right)

        # swap array[pivot] and array[left]
        Array[p_loc], Array[left] = Array[left], Array[p_loc]
        p_loc = Partition(Array, left, right)

        QuickSort(Array, left, p_loc - 1)
        QuickSort(Array, p_loc + 1, right)

        return


def Partition(Array: list, left: int, right: int):
    pivot = Array[left]
    p_loc = left + 1

    for unsorted in range(left + 1, right + 1):
        if Array[unsorted] < pivot:
            Array[unsorted], Array[p_loc] = Array[p_loc], Array[unsorted]
            p_loc = p_loc + 1

    # immutability
    Array[p_loc - 1], Array[left] = Array[left], Array[p_loc - 1]

    return p_loc - 1


def ChoosePivot(left: int, right: int):
    return np.random.randint(left, right)

ls1 = [3, 2, 5, 7, 6, 7, 21, 32]
ls2 = [4, 2, 2, 4, 3, 5, 5, 9]
ls3 = [2148, 9058, 7742, 3153, 6324, 609, 7628, 5469, 7017, 504]
ls4 = [2148, 9058, 7742, 3153, 6324, 609, 7628, 5469, 7017, 504, 4092, 1582, 9572, 1542, 5697, 2081, 4218, 3130, 7923, 9595, 6558, 3859, 9832, 3062, 6788, 7578, 7432, 479, 8439, 9079, 7173, 2667, 2770, 2655, 972, 4264, 2014, 3171, 4715, 345, 4388, 3816, 8887, 3915, 3490, 2327, 123, 4596, 4307, 8737, 4007, 6798, 6551, 1627, 1190, 4984, 2480, 3404, 2027, 4778, 2951, 2795, 5002, 8121, 8910, 9593, 5254, 448, 6237, 5565, 1816, 392, 8143, 9310, 9293, 3138, 4869, 6756, 872, 6183, 3517, 3513, 1676, 5498, 9172, 5739, 6108, 7538, 7671, 5780, 8666, 540, 9771, 6837, 9341, 1590, 5689, 1605, 1103, 5859]
QuickSort(ls1, right=len(ls1) - 1)
print(ls1)
QuickSort(ls2, right=len(ls2) - 1)
print(ls2)
QuickSort(ls3, right=len(ls3) - 1)
print(ls3)
QuickSort(ls4, right=len(ls4) - 1)
print(ls4)
