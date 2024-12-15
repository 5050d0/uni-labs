sorts=["SORT_QUICK", "SORT_BUBBLE", "SORT_HEAP"]
field=["FIELD_MEANING", "FIELD_WORD", "FIELD_STRESS"]
direction=["DIRECTION_NORMAL","DIRECTION_REVERSE"]

for i in sorts:
    for j in field:
        for k in direction:
#            print(f"int comp_{i}_{j}_{k}(record *a,record* b);")
            print(f"int comp_{i}_{j}_{k}(record *a,record* b)"+"{")
            if j == "FIELD_STRESS":
                if k =="DIRECTION_NORMAL":
                    print("return a->stress-b->stress;")
                else:
                    print("return b->stress-a->stress;")
            else:
                if j=="FIELD_MEANING":
                    a="meaning"
                else:
                    a="word"
                if k=="DIRECTION_NORMAL":
                    print(f"return strcmp(a->{a},b->{a});")
                else:
                    print(f"return strcmp(b->{a},a->{a});")
                    
            print("}")
