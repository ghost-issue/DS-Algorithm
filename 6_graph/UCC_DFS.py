# Undirected Connected Components(DFS)
def UCC(graph: dict):
    numCC = 0
    CC = {}
    for v in graph.keys():
        CC[v] = -1

    for key in graph.keys():
        if CC[key] == -1:
            numCC = numCC + 1
            CC[key] = 1

            stack = []
            stack.append(key)

            while len(stack) != 0:
                v = stack.pop()

                if CC[v] == -1:
                    CC[v] = 1

                for node in graph[v]:
                    if CC[node] == -1:
                        stack.append(node)

    return numCC


graphA = {}
graphA["s"] = ["a", "b"]
graphA["a"] = ["c", "s"]
graphA["c"] = ["a", "b", "e", "d"]
graphA["d"] = ["c", "b", "e"]
graphA["b"] = ["s", "d", "c"]
graphA["e"] = ["c", "d"]
print(UCC(graphA))

graphB = {}
graphB["s"] = ["a", "b"]
graphB["c"] = ["d"]
graphB["d"] = ["c"]
graphB["a"] = ["s", "e"]
graphB["e"] = ["a"]
graphB["f"] = ["f"]
graphB["b"] = ["s"]
print(UCC(graphB))

graphC = {}
graphC[1] = [3, 5]
graphC[3] = [1, 5]
graphC[5] = [1, 3, 7, 9]
graphC[7] = [5]
graphC[9] = [5]
graphC[2] = [4]
graphC[4] = [2]
graphC[8] = [6]
graphC[6] = [8, 10]
graphC[10] = [6]
print(UCC(graphC))
