import os, subprocess
import numpy as np
def run(n):
    t=[f"./runspeedtest.a", f"{n}"]
    a = subprocess.check_output(t)
    return np.array(list(map(float,str(a)[2:-1].split("\\n")[:-1])))

    #return (run(n,sort,"stress")+run(n,sort,"meaning")+run(n,sort,"word"))/3

results = []
for n in range(100000,4500000,100000):
    print("=",end="")
    print(n)
    results.append(sum([run(n) for _ in range(15)]))
with open(f"vis/results","w") as file:
    file.write(str(results))

print()
print("DONE!")
        

