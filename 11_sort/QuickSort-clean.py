import numpy as np

# clean version, extra 1 loop
def QuickSort(Array: list):
    if len(Array) < 2:
        return Array
    else:
        p_loc = ChoosePivot(len(Array) - 1)
        pivot = Array[p_loc]
        Array[0], Array[p_loc] = Array[p_loc], Array[0]

        # Partition
        less = [i for i in Array[1:] if i <= pivot]
        greater = [i for i in Array[1:] if i > pivot]

        return QuickSort(less) + [pivot] + QuickSort(greater)

def ChoosePivot(right: int):
    return np.random.randint(0, right)


ls1 = [3, 2, 5, 7, 6, 7, 21, 32]
ls2 = [4, 2, 2, 4, 3, 5, 5, 9]
ls3 = [2148, 9058, 7742, 3153, 6324, 609, 7628, 5469, 7017, 504]
ls4 = [2148, 9058, 7742, 3153, 6324, 609, 7628, 5469, 7017, 504, 4092, 1582, 9572, 1542, 5697, 2081, 4218, 3130, 7923, 9595, 6558, 3859, 9832, 3062, 6788, 7578, 7432, 479, 8439, 9079, 7173, 2667, 2770, 2655, 972, 4264, 2014, 3171, 4715, 345, 4388, 3816, 8887, 3915, 3490, 2327, 123, 4596, 4307, 8737, 4007, 6798, 6551, 1627, 1190, 4984, 2480, 3404, 2027, 4778, 2951, 2795, 5002, 8121, 8910, 9593, 5254, 448, 6237, 5565, 1816, 392, 8143, 9310, 9293, 3138, 4869, 6756, 872, 6183, 3517, 3513, 1676, 5498, 9172, 5739, 6108, 7538, 7671, 5780, 8666, 540, 9771, 6837, 9341, 1590, 5689, 1605, 1103, 5859]
print(QuickSort(ls1))
print(QuickSort(ls2))
print(QuickSort(ls3))
print(QuickSort(ls4))
