# from top left corner to bottom right corent with n*m dots
# only move down or right 1 unit a time
# How many combinations?

# recursion
def paths(n, m):
    if n == 0 and m == 0:
        return 0
    elif n == 0 or m == 0:
        return 1
    else:
        return paths(n-1, m) + paths(n, m-1)

#test
print(paths(3, 3))
print(paths(8, 7))
