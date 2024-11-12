# Directed Acyclic Graph(DAG)
# topological ordering(sort) is possible <=> graph has no directed cycle
# if it is a DAG, it has at least 1 topological ordering(sort)
visited = {}
order = {}
curLabel = 0

def TopoSort(graph: dict):
    global curLabel
    global visited
    curLabel = len(graph)

    for v in graph.keys():
        visited[v] = -1

    #if it has toposorts, it will show one
    for key in graph.keys():
        if visited[key] == -1:
            DFS_Topo(graph, key)

def DFS_Topo(graph: dict, vertex):
    global order
    global visited
    global curLabel
    visited[vertex] = 0

    for node in graph[vertex]:
        if visited[node] == -1:
            DFS_Topo(graph, node)

    order[vertex] = curLabel
    curLabel = curLabel - 1

graphA = {}
graphA["s"] = ["w", "v"]
graphA["v"] = ["t"]
graphA["w"] = ["t"]
graphA["t"] = ["t"]
TopoSort(graphA)
print(order)

graphB = {}
graphB["v"] = ["t"]
graphB["s"] = ["w", "v"]
graphB["w"] = ["t"]
graphB["t"] = ["t"]
TopoSort(graphB)
print(order)

#init
visited = {}
order = {}
curLabel = 0

graphC = {}
graphC[1] = [3]
graphC[2] = [4, 10]
graphC[3] = [5, 11]
graphC[4] = [7]
graphC[5] = [1, 7, 9]
graphC[6] = [10]
graphC[7] = [9]
graphC[8] = [6]
graphC[9] = [2, 4, 8]
graphC[10] = [8]
graphC[11] = [6, 8]
TopoSort(graphC)
print(order)
