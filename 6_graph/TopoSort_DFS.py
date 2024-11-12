# Topological Sorting(DFS)
# init visited
visited = {}
order = {}
curLabel = 0


def Build_visited(graph: dict):
    global curLabel
    global visited

    for v in graph.keys():
        visited[v] = -1

    curLabel = len(graph)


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
#graphA["s"] = ["v", "w"]
graphA["v"] = ["t"]
graphA["w"] = ["t"]
graphA["t"] = ["t"]
Build_visited(graphA)
DFS_Topo(graphA, "s")
print(order)

#init
visited = {}
order = {}
curLabel = 0

graphB = {}
graphB[1] = [3]
graphB[2] = [4, 10]
graphB[3] = [5, 11]
graphB[4] = [7]
graphB[5] = [1, 7, 9]
graphB[6] = [10]
graphB[7] = [9]
graphB[8] = [6]
graphB[9] = [2, 4, 8]
graphB[10] = [8]
graphB[11] = [6, 8]
Build_visited(graphB)
DFS_Topo(graphB, 1)
print(order)
