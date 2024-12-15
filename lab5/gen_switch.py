sorts=["SORT_QUICK", "SORT_BUBBLE", "SORT_HEAP"]
field=["FIELD_MEANING", "FIELD_WORD", "FIELD_STRESS"]
direction=["DIRECTION_NORMAL","DIRECTION_REVERSE"]
print("switch (method){")
for i in sorts:
    print(f"case {i}:")
    print("switch (field){")
    for j in field:
        print(f"case {j}:")
        print("switch (direction){")
        for k in direction:
            print(f"case {k}:")
            print( f"return comp_{i}_{j}_{k};")
            print("break;")
        print("}\nbreak;")
    print("}\nbreak;")
print("}")
            
