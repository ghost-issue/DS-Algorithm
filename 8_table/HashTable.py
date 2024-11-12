import hashlib

# Hash Table(array)
# Chaining
# [0:[], 1:[] ...]
class HashTable:
    def __init__(self, array: list, len: int) -> None:
        self.array = array 
        self.len = len
        self.array = [[] for _ in range(len)]
        # Warning: Modifying one sublist affects all of them, because they all reference the same list.
        # self.array = [[]] * len # [] is mutable
        # self.array = [[3]] * len # [3] is mutable
        # self.array = [3] * len # working, because 3 is immutable

    def Lookup(self, n):
        index = self.PreProcess(n)

        if n in self.array[index]:
            return True
        else:
            return False

    def Insert(self, n):
        index = self.PreProcess(n)

        if n in self.array[index]:
            pass
        else:
            self.array[index].append(n)

    def Delete(self, n):
        index = self.PreProcess(n)

        if n in self.array[index]:
            self.array[index].remove(n)
        else:
            pass

    def PreProcess(self, n):
        n = str(n)
        data = n.encode("utf-8")
        h = hashlib.md5()
        h.update(data)
        h_str = h.hexdigest()

        index = self.String2Index(h_str)
        
        return index

    def String2Index(self, h_str: str):
        index = 0

        for char in h_str:
            index = index + ord(char)

        return index % self.len


arr1 = []
ht1 = HashTable(arr1, 25)
ht1.Insert("abc")
ht1.Insert("aaa")
ht1.Insert("aba")
ht1.Insert("aaa")
print(ht1.array)
ht1.Insert(5)
ht1.Insert(33)
print(ht1.array)
print(ht1.Lookup(4))
print(ht1.Lookup(5))
print(ht1.Lookup("aaa"))
ht1.Delete(4)
ht1.Delete(5)
ht1.Delete("abc")
print(ht1.array)
