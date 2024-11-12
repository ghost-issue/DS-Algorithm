# Strongly Connected Components(DFS Recursive)
# sink SCC: an SCC with no outgoing edges
# source SCC: an SCC with no incoming edges
#
# graph(rev) = graph(transpose, in adjacency matrix)
visited = {}
order = {}
curLabel = 0
scc = {}
numSCC = 0


def Kosaraju(graph: dict):
    global visited
    global numSCC
    graph_rev = {}

    # reverse graph
    for node in graph.keys():
        graph_rev[node] = []
        for key, ls in graph.items():
            if node in ls:
                graph_rev[node].append(key)

    # init visited
    for node in graph_rev.keys():
        visited[node] = -1

    TopoSort(graph_rev)

    # init visited
    for node in graph.keys():
        visited[node] = -1

    sorted_order = dict(sorted(order.items()))

    for vertex in sorted_order.values():
        if visited[vertex] == -1:
            numSCC = numSCC + 1
            DFS_SCC(graph, vertex)


def DFS_SCC(graph: dict, vertex):
    global visited
    global numSCC
    global scc
    visited[vertex] = 0
    scc[vertex] = numSCC

    for node in graph[vertex]:
        if visited[node] == -1:
            DFS_SCC(graph, node)


# TopoSort part
def TopoSort(graph: dict):
    global curLabel
    global visited
    curLabel = len(graph)

    for v in graph.keys():
        visited[v] = -1

    # if it has toposorts, it will show one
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

    # Toposort for SCC
    order[curLabel] = vertex
    curLabel = curLabel - 1


def GraphRev(graph: dict):
    graph_rev = {}
    # reverse graph
    for node in graph.keys():
        graph_rev[node] = []
        for key, ls in graph.items():
            if node in ls:
                graph_rev[node].append(key)

    return graph_rev


graphA = {}
graphA[1] = [3]
graphA[2] = [4, 10]
graphA[3] = [5, 11]
graphA[4] = [7]
graphA[5] = [1, 7, 9]
graphA[6] = [10]
graphA[7] = [9]
graphA[8] = [6]
graphA[9] = [2, 4, 8]
graphA[10] = [8]
graphA[11] = [6, 8]
Kosaraju(graphA)
print(visited)
print(order)
print(scc)

visited = {}
order = {}
curLabel = 0
scc = {}
numSCC = 0
Kosaraju(GraphRev(graphA))
print(visited)
print(order)
print(scc)

visited = {}
order = {}
curLabel = 0
scc = {}
numSCC = 0
graphB = {}
graphB[1] = [4]
graphB[2] = [8]
graphB[3] = [6]
graphB[4] = [7]
graphB[5] = [2]
graphB[6] = [9]
graphB[7] = [1]
graphB[8] = [5, 6]
graphB[9] = [7, 3]
Kosaraju(GraphRev(graphB))
print(visited)
print(order)
print(scc)

visited = {}
order = {}
curLabel = 0
scc = {}
numSCC = 0
graphC = {}
graphC[1] = [2]
graphC[2] = [3, 4, 5]
graphC[3] = [6]
graphC[4] = [5, 7]
graphC[5] = [2, 6, 7]
graphC[6] = [3, 8]
graphC[7] = [8, 10]
graphC[8] = [7]
graphC[9] = [7]
graphC[10] = [9, 11]
graphC[11] = [12]
graphC[12] = [10]
Kosaraju(GraphRev(graphC))
print(visited)
print(order)
print(scc)
