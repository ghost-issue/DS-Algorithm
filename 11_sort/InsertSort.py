def InsertSort(ls: list):
    if len(ls) > 1:
        sorted_index = 0
        for i in range(1, len(ls)):
            for j in range(i, 0, -1):
                if(ls[sorted_index] > ls[j]):
                    ls[sorted_index], ls[j] = ls[j], ls[sorted_index]
                    sorted_index = sorted_index - 1

                    if sorted_index == -1:
                        break
                else:
                    break
            sorted_index = i

ls1 = [3, 2, 4, 5, 6, 2, 5, 6, 1]
ls2 = [4, 3]
ls3 = [2, 4, 5, 6, 77]
InsertSort(ls1)
InsertSort(ls2)
InsertSort(ls3)
print(ls1)
print(ls2)
print(ls3)
