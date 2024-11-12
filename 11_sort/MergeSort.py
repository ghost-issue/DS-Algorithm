# divide
def MergeSort(array):
    if len(array) < 2:
        return array
    else:
        array_half = len(array) // 2
        left = array[0:array_half] # [start:end)
        right = array[array_half:]
        return Merge(MergeSort(left), MergeSort(right))

# conquer
def Merge(left, right):
    newArray = []

    while(len(left) != 0 and len(right) != 0):
        if left[0] <= right[0]:
            newArray.append(left.pop(0))
        else:
            newArray.append(right.pop(0))

    # only one array(left or right) have elements
    newArray = newArray + left + right
 
    return newArray

arr1 = [4, 2, 6, 5, 9]
arr2 = [5]
arr3 = []
arr4 = [4, 2, 2, 4, 3, 5, 5, 9]
print(MergeSort(arr1))
print(MergeSort(arr2))
print(MergeSort(arr3))
print(MergeSort(arr4))
