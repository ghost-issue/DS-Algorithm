#min-heap
import heapq
import math


def Dijkstra(graph: dict, vertex):
    X = {} # dict:{v:key(v), s:key(s)...}
    h = [] # heap:[(key(s), s), (key(v), v)...]
    for v in graph.keys():
        if v == vertex:
            h.append((0, v))
        else:
            h.append((math.inf, v))
    
    heapq.heapify(h)

    while len(h) != 0:
        key_v, v = heapq.heappop(h)
        X[v] = key_v
        len_v = key_v

        i = 1
        even_graph = graph[v][0::2]
        for node in even_graph:
            if node not in X.keys():
                key_node = remove(h, node)
                len_node = min(key_node, len_v + graph[v][i])
                heapq.heappush(h, (len_node, node))
            i = i + 2

    return X


def remove(ls: list, elem):
    value = math.inf
    for sublist in ls:
        if sublist[1] == elem:
            value = sublist[0]
            ls.remove(sublist)

    return value


# [vertex, length, vertex, length]
graphA = {}
graphA[1] = [2, 1, 8, 2]
graphA[2] = [1, 1, 3, 1]
graphA[3] = [2, 1, 4, 1]
graphA[4] = [3, 1, 5, 1]
graphA[5] = [4, 1, 6, 1]
graphA[6] = [5, 1, 7, 1]
graphA[7] = [6, 1, 8, 1]
graphA[8] = [7, 1, 1, 2]
print(Dijkstra(graphA, 1))


graphB = {}
graphB["v"] = ["t", 6, "w", 2]
graphB["s"] = ["w", 4, "v", 1]
graphB["w"] = ["t", 3]
graphB["t"] = ["t", 0]
print(Dijkstra(graphB, "s"))


graphC = {}
graphC[0] = [1, 8, 5, 1]
graphC[1] = [0, 3, 2, 1]
graphC[2] = [0, 5, 3, 2, 4, 2]
graphC[3] = [1, 4, 2, 6, 4, 7, 5, 3]
graphC[4] = []
graphC[5] = [3, 2, 4, 8]
print(Dijkstra(graphC, 0))
