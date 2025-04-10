file_without_extention = "rn_01_a1_s1_e1_k1"
file_name_li = file_without_extention.split("_")
if ( len(file_name_li) < 5):
    pass
else:
    file_name_li = file_name_li[0: len(file_name_li)-4]
    trimmed_name = ""
    for w in file_name_li:
        trimmed_name += w
        trimmed_name += "_"
    trimmed_name = trimmed_name[:len(trimmed_name)-1]
    print(trimmed_name)
