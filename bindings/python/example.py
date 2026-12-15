from linkedlist import LinkedList, LinkedListError

lst = LinkedList()
lst.push_back(10)
lst.push_back(20)
lst.push_front(5)

print("Uzunluk:", len(lst))
print("Indeks 1:", lst.get(1))
print("Dizi:", lst.to_list())
print("Cikarilan:", lst.pop_front())
print("Kalan dizi:", lst.to_list())

for (i, x) in enumerate(lst):
    print(f"lst[{i}]:", x)
print("lst[0]:", lst[0])
print(lst)
print("is 10 included:", 10 in lst)

try:
    lst.get(99)
except LinkedListError as e:
    print("Beklenen hata:", e)

lst.close()
