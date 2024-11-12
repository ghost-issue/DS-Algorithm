import queue


# Data structure require: adjacency list(dict) and distance list(dict)
# BFS build by queue
# level2v: level between vertex and vertex
def BFS(graph: dict, vertex):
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
        level2v = dist[v]

        for node in graph[v]:
            if dist[node] == -1:
                dist[node] = level2v + 1
                q.put(node)

    return dist


# dict
graphA = {}
graphA["s"] = ["a", "b"]
graphA["a"] = ["c", "s"]
graphA["c"] = ["a", "b", "e", "d"]
graphA["d"] = ["c", "b", "e"]
graphA["b"] = ["s", "d", "c"]
graphA["e"] = ["c", "d"]

print(BFS(graphA, "s"))

graphB = {}
graphB['A'] = ['B', 'C', 'D']
graphB['B'] = ['A', 'E']
graphB['C'] = ['A', 'E', 'F', 'G', 'H']
graphB['D'] = ['A', 'H']
graphB['E'] = ['B', 'C', 'F']
graphB['F'] = ['C', 'E', 'I']
graphB['G'] = ['C', 'H', 'I']
graphB['H'] = ['C', 'D', 'G']
graphB['I'] = ['F', 'G']
print(BFS(graphB, "A"))
