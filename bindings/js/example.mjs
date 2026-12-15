import { load, LinkedListError } from "./linkedlist/index.js";

const { LinkedList } = await load();
const lst = new LinkedList();

lst.pushBack(10);
lst.pushBack(20);
lst.pushFront(5);

console.log("Uzunluk:", lst.length);
console.log("Indeks 1:", lst.get(1));
console.log("Dizi:", lst.toArray());
console.log("Cikarilan:", lst.popFront());
console.log("Kalan:", String(lst));
for (const x of lst) console.log("eleman:", x);

try {
  lst.get(99);
} catch (e) {
  if (e instanceof LinkedListError) console.log("Beklenen hata:", e.message);
  else throw e;
}

// Buyuk deger: int64 siniri (Number bunu tutamaz, BigInt tutar)
lst.pushBack(9223372036854775807n);
console.log("Buyuk deger:", lst.toArray().at(-1));

lst.close();
