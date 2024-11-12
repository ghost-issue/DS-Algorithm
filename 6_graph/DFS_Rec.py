# DFS Recursive version
# init dist
dist = {}
def Build_dist(graph: dict):
    global dist

    for v in graph.keys():
        dist[v] = -1


def DFS(graph: dict, vertex, level=0):
    dist[vertex] = level

    for node in graph[vertex]:
        if dist[node] == -1 or dist[node] > level + 1:
            DFS(graph, node, level + 1)


graphA = {}
graphA["s"] = ["a", "b"]
graphA["a"] = ["c", "s"]
graphA["c"] = ["a", "b", "e", "d"]
graphA["d"] = ["c", "b", "e"]
graphA["b"] = ["s", "d", "c"]
graphA["e"] = ["c", "d"]

Build_dist(graphA)
DFS(graphA, "s")
print(dist)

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

dist = {}
Build_dist(graphB)
DFS(graphB, 'A')
print(dist)
