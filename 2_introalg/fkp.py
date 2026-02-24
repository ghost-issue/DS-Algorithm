# [name, value, weight]
objs = [
    ["water", 400, 850],
    ["banana", 150, 500],
    ["toast", 120, 200],
    ["vegetable", 150, 300],
]


def knapsack_problem(weight, objs: list):
    greedy = ["empty", 0]
    for obj in objs:
        if obj[1] / obj[2] > greedy[1]:
            greedy[0] = obj[0]
            greedy[1] = obj[1] / obj[2]

    greedy[1] = greedy[1] * weight

    return greedy


# test
print(knapsack_problem(1000, objs)) # toast $600
