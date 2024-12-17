import matplotlib.pyplot as plt
import pandas as pd

sort = "quick"
with open(f"vis/results_{sort}","r") as file:
    y = eval(file.read()) 

x = list(range(5,5000,5))



plt.plot(x,y)
plt.savefig(f"vis/graph_{sort}")
plt.show()