import heapq

def HeapSort(ls: list):
    h = []
    for value in ls:
        heapq.heappush(h, value)

    return [heapq.heappop(h) for i in range(len(h))]


ls1 = [3, 2, 4, 5, 6, 2, 5, 6, 1]
print(HeapSort(ls1))
