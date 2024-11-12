# DFS Iterative version
# visited: sequence of visit
def DFS(graph: dict, vertex):
    visited = {}
    for v in graph.keys():
        visited[v] = -1

    stack = []
    stack.append(vertex)
    visit_seq = 0

    while len(stack) != 0:
        v = stack.pop()

        if visited[v] == -1:
            visited[v] = visit_seq
            visit_seq = visit_seq + 1

            for node in graph[v]:
                if visited[node] == -1:
                    stack.append(node)

    return visited


graphA = {}
graphA["s"] = ["a", "b"]
graphA["a"] = ["c", "s"]
graphA["c"] = ["a", "b", "e", "d"]
graphA["d"] = ["c", "b", "e"]
graphA["b"] = ["s", "d", "c"]
graphA["e"] = ["c", "d"]

print(DFS(graphA, "s"))

graphB = {}
graphB["A"] = ["B", "C", "D"]
graphB["B"] = ["A", "E"]
graphB["C"] = ["A", "E", "F", "G", "H"]
graphB["D"] = ["A", "H"]
graphB["E"] = ["B", "C", "F"]
graphB["F"] = ["C", "E", "I"]
graphB["G"] = ["C", "H", "I"]
graphB["H"] = ["C", "D", "G"]
graphB["I"] = ["F", "G"]
print(DFS(graphB, "A"))
