import matplotlib.pyplot as plt
import pandas as pd
import numpy as np
def get_data(sort):
    array = np.array
    with open("vis/results","r") as file:
        return np.matrix(eval(file.read()))
def fit_log(x,y):
    log_x = np.log(x)
    a, c = np.polyfit(log_x, y, 1)
    x_fit = [i for i in range(50_000,4_500_000,5_000)]
    y_fit = np.log(x_fit)*a+c
    return x_fit,y_fit




def draw_one_func(ax,x,y, i):
    x_fit,y_fit = fit_log(x,y)
       
    ax.plot(x,y,color=colors[i],label=names[i])
    ax.plot(x_fit,y_fit,color="grey",label="c+a*log(x) approximation of "+names[i])


    ax.legend(loc="upper left")
    ax.set_title(f"Function: {names[i]}")

def draw_all(ax,x,data):
    for i in range(4):
        y = data[:,i]
        ax.plot(x,y,color=colors[i],label=names[i])
    ax.set_title("All functions")
    ax.legend(loc="upper left")
def draw_fits(ax,x,data):
    
    for i in range(4):
        y = data[:,i]
        fits=fit_log(x,y)
        ax.plot(fits[0],fits[1],color=colors[i],label="c+a*log(x) approximation of "+names[i])
    ax.set_title("All fits")

colors=["green","red","blue","black","grey","purple"]
names= ["insert","delete","find","find_close"]
    

    
def main():
    # plt.ylabel("Time of 5,000,000 operations  [s]")
    # plt.xlabel("Number of elements in array")

    x = list(range(100_000,4_200_000,200_000))
    data =get_data(1)
    print(data)
    j=0
    fig, ax = plt.subplots(3,2)
    ax = ax.flatten()

    for i in range(4):
        y = data[:,i]
        draw_one_func(ax[i], x,y,i)

    draw_all(ax[4],x,data)
    draw_fits(ax[5],x,data)
        
        
    plt.legend(loc="upper left")
    plt.savefig("vis/graph")
    plt.show()  
if __name__=="__main__":
    main()
