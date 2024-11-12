# Based on BFS
# Shortest Path(edges have value)
#
# Simplify: if a edge's length is l, why not think in BFS(BFS is special case of edge equal 1)?
# Ans: (a->b, edge's length l) it have l-1 nodes between a and b in BFS case
#
# Limit of Dijkstra's algorithm isn't working on negative weight
import queue


def Dijkstra(graph: dict, vertex):
    dist = {}
    for v in graph.keys():
        if v == vertex:
            dist[v] = 0
        else:
            dist[v] = -1

    q = queue.Queue()
    q.put(vertex)

    while not q.empty():
        v = q.get()
        len_v = dist[v]

        i = 1
        even_graph = graph[v][0::2]
        for node in even_graph:
            if dist[node] == -1 or dist[node] > len_v + graph[v][i]:
                dist[node] = len_v + graph[v][i]
                q.put(node)
            i = i + 2

    return dist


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
