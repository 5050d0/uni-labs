import os, subprocess

def run(n,sort,field):
    t=[f"./runprog2.a", f"-n", f"{n}", f"-s",f"{sort}", f"-d",f"{field}"]
    a = subprocess.check_output(t)
    return float(str(a)[2:-1]) # 10 раз
def get_n(n,sort):
    return (run(n,sort,"stress")+run(n,sort,"meaning")+run(n,sort,"word"))/30

sorts = ["quick","heap","bubble"]
for sort in sorts:
    print(f"Start {sort}")
    results = []
    for n in range(5,5000,5):
        if n%50==0:
            print("=",end="")
            print(n)
        results.append(get_n(n,sort))

    with open(f"vis/results_{sort}","w") as file:
        file.write(str(results))
    print()
    print(sort,"DONE!")
        

