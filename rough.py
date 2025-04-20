s1 = '''0
1
5
9
21
31
35
40
60
78
85
88
91
92
101
108
116
124
137
158
205
206
212
216
225
240
242
255
265
283
320
322
325
337
348
362
363
403
404
407
413
421
422
426
428
445
480
489
495
499'''

s2 = '''5
9
21
22
31
35
40
49
60
78
85
88
91
92
101
108
116
124
137
158
205
206
212
216
225
240
242
255
265
283
320
322
325
337
348
362
363
403
404
407
413
421
422
426
428
445
480
489
495
499'''


# Convert multiline strings to sets of numbers
set1 = set(map(int, s1.strip().splitlines()))
set2 = set(map(int, s2.strip().splitlines()))

# Find differences
only_in_s1 = set1 - set2
only_in_s2 = set2 - set1

# Print results
print("Numbers in s1 but not in s2:")
for num in sorted(only_in_s1):
    print(num)

print("\nNumbers in s2 but not in s1:")
for num in sorted(only_in_s2):
    print(num)
