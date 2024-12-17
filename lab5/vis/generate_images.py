import matplotlib.pyplot as plt
import pandas as pd
"""
sort = "heap"
with open(f"vis/results_{sort}","r") as file:
    y = eval(file.read()) 
x = list(range(5,5000,5))
plt.plot(x,y)

"""
sorts = ["quick","heap","bubble"]
x = list(range(5,5000,5))
for sort in sorts:
    with open(f"vis/results_{sort}","r") as file:
        y = eval(file.read()) 
    plt.plot(x,y)

plt.ylabel("Time  [0.1 s]")
plt.xlabel("Number of elements in array")


plt.savefig(f"vis/graph_all")
plt.show()