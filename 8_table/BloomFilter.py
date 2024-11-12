import hashlib


class Bloom:
    def __init__(self, array: list, len: int) -> None:
        self.array = array
        self.len = len
        self.array = [False for i in range(len)]

    def Lookup(self, n):
        index = self.PreProcess(n)
        return self.array[index]

    def Insert(self, n):
        index = self.PreProcess(n)

        if not self.array[index]:
            self.array[index] = True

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
ht1 = Bloom(arr1, 25)
ht1.Insert("abc")
ht1.Insert("aaa")
ht1.Insert("aba")
ht1.Insert("aaa")
print(ht1.array)
print(ht1.Lookup(5)) # collision
ht1.Insert(5)
ht1.Insert(33)
print(ht1.array)
print(ht1.Lookup(4))
print(ht1.Lookup(5))
print(ht1.Lookup("abc"))
