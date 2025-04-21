import matplotlib.pyplot as plt
import pandas as pd
import numpy as np
def get_data(sort):
    with open(f"vis/results","r") as file:
        return pd.array(eval(file.read()))/10 

def gen_file(z):

    x = list( range(100000,5000000,50000))
    colors = {
        "insert":"green",
        "delete":"red",
        "find":"blue",
        "find_close":"black"
    }
    if z=="all":
        data =get_data(1)
        j=0
        for i in ["insert","delete","find","find_close"]:
            y = data[:,j]
            j+=1
            plt.plot(x,y,color=colors[i],label=i)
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
gen_file("all")
plt.clf()
