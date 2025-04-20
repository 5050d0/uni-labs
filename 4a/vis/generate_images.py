import matplotlib.pyplot as plt
import pandas as pd
import numpy as np
def get_data(sort):
    with open(f"vis/results_{sort}","r") as file:
        return pd.array(eval(file.read()))/10 

def gen_file(z):

    x = list(range(5,5000,5))
    sorts = ["quick","heap","bubble"]
    colors = {
        "quick":"green",
        "heap":"red",
        "bubble":"blue"
    }
    if z=="all":
        
        for sort in sorts:
            y = get_data(sort)
            plt.plot(x,y,color=colors[sort],label=sort)
            plt.legend(loc="upper left")
    if z=="two":
        for sort in ["heap","quick"]:
            y = get_data(sort)
            plt.plot(x,y,color=colors[sort],label=sort)
        
        #k = (np.array(y)/(np.log2(x)*x)).mean()
        #plt.plot(x,np.log2(x)*x*k,color="purple")
    if z=="bubble":
        sort = z
        y = get_data(sort)

        plt.plot(x,y,color=colors[sort],label=z)
        k = (pd.array(y) / (pd.array(x)**2) ).mean()
        plt.plot(x,[i**2 * k for i in x],color="red",label="k*x^2")
    if z=="quick":
        sort=z
        y = pd.array(get_data(sort))
        plt.plot(x,y,color=colors[sort],label=sort)
        k = (np.array(y)/(np.log2(x)*x)).mean()
        plt.plot(x,np.log2(x)*x*k,color="purple",label="k*x*log2(x)")
    if z=="heap":
        sort=z
        y = pd.array(get_data(sort))
        plt.plot(x,y,color=colors[sort],label=sort)
        k = (np.array(y)/(np.log2(x)*x)).mean()
        plt.plot(x,np.log2(x)*x*k,color="purple",label="k*x*log2(x)")
    plt.legend(loc="upper left")
    plt.ylabel("Time  [s]")
    plt.xlabel("Number of elements in array")


    plt.savefig(f"vis/graph_{z}")
    #plt.show()
for i in ["all","two","quick","bubble","heap"]:
    
    gen_file(i)
    plt.clf()