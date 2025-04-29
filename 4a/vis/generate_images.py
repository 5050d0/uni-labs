import matplotlib.pyplot as plt
import pandas as pd
import numpy as np
def get_data(sort):
    array = np.array
    with open(f"vis/results","r") as file:
        return np.matrix(eval(file.read()))

def gen_file(z):

    # x = list( range(100000,5000000,5000))
    x = list(range(100_000,4_600_000,300_000))
    colors = {
        "insert":"green",
        "delete":"red",
        "find":"blue",
        "find_close":"black"
    }
    data =get_data(1)
    print(data)
    j=0
    for i in ["insert","delete","find","find_close"]:
        y = data[:,j]
        j+=1
        plt.plot(x,y,color=colors[i],label=i)
        plt.legend(loc="upper left")
    plt.legend(loc="upper left")
    plt.ylabel("Time of 5,000,000 operations  [s]")
    plt.xlabel("Number of elements in array")

    plt.savefig(f"vis/graph_{z}")
    plt.show()  
gen_file("all")
plt.clf()
