#!/usr/bin/env python3

from collections import Counter
from functools import reduce

fp = open(0, "r")
X = [int(x) for x in fp.read().split()]
c = Counter(X)
silver = reduce(lambda acc, x: x[0] * acc, c.most_common(3), 1)
gold = reduce(lambda acc, x: x[0] * acc, c.most_common()[-3:], 1)
print(silver, gold, sep="\n")
