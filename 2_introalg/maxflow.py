# Ford-Fulkerson Algorithm(a BFS variant of Edmonds-Karp Algorithm)
# source(s) => sink(t)
# 
# Graph上的weight改成capacity
# Residual Networks s <= t: 已流通的通道。減去已通過的流量所剩下的叫作residual capacity
# Augmenting Path s => t: 在Redidaul Networks上可以增加的流量
import queue
import numpy as np

# adjacency matrix
class MaxFlow:
    def __init__(self, n: int, start: int) -> None:
        self.n = n
        self.adj_matrix = np.zeros((n*n), dtype=int)
        self.dist = self.BFS(start)

    def add_edge(self, a: int, b: int, capacity: int):
    def FordFulkerson(self):
    def BFS(self, start: int):
        dist = []
        for v in range(self.n):
            if v == start:
                dist.insert(v, 0)
            else:
                dist.insert(v, -1)

        q = queue.Queue()
        q.put(start)

        while not q.empty():
            v = q.get()

            for i in range(self.n):
                if self.adj_matrix[v, i] > 0 or :
                    dist[i] =
    def MinCapacity(self):
