def SelectSort(ls: list):
    if len(ls) > 1:
        for i in range(0, len(ls)):
            mini_index = i
            for j in range(i+1, len(ls)):
                if(ls[mini_index] > ls[j]):
                    mini_index = j

            ls[i], ls[mini_index] = ls[mini_index], ls[i]

ls1 = [3, 2, 4, 5, 6, 2, 5, 6, 1]
ls2 = [4, 3]
ls3 = [2, 4, 5, 6, 77]
SelectSort(ls1)
SelectSort(ls2)
SelectSort(ls3)
print(ls1)
print(ls2)
print(ls3)
