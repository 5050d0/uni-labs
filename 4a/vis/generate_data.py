import os, subprocess

def run(n):
    t=[f"./runspeedtest.a", f"{n}"]
    a = subprocess.check_output(t)
    return list(map(float,str(a)[2:-1].split("\\n")[:-1]))

    #return (run(n,sort,"stress")+run(n,sort,"meaning")+run(n,sort,"word"))/3

results = []
for n in range(100000,5000000,50000):
    print("=",end="")
    print(n)
    results.append(run(n))
with open(f"vis/results","w") as file:
    file.write(str(results))

print()
print(sort,"DONE!")
        

