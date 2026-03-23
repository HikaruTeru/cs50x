import sys

names = ["qihua","dengta","su","qingyuan","xinghai"]

name = input("Name: ")

if name in names:
    print("found")
    sys.exit(0)

print("Not found")
sys.exit(1)


