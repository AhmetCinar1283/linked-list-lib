# linked-list-wasm

Small **educational** singly linked list written in C and compiled to
WebAssembly. Works in Node.js and in browsers (bundlers such as Vite, webpack,
Next.js). For real work, native arrays are faster.

## Install

```bash
npm install linked-list-wasm
```

## Usage

```js
import { load } from "linked-list-wasm";

const { LinkedList } = await load();
const list = new LinkedList();

list.pushBack(10);
list.pushBack(20);
list.pushFront(5);

console.log(list.length);     // 3
console.log(list.get(1));     // 10n
console.log(list.toArray());  // [5n, 10n, 20n]
console.log(list.popFront()); // 5n

list.close();                 // frees the WebAssembly memory
```

## Notes

- Values are 64-bit integers, so they are returned as **`BigInt`** (`10n`).
  `pushFront` / `pushBack` accept `number` or `bigint`. Use `Number(x)` to convert.
- Call **`close()`** when you are done. WebAssembly memory is not garbage collected.
- Errors are thrown as `LinkedListError` with a numeric `status`.

## API

| Member | Description |
|---|---|
| `await load()` | Loads the module, returns `{ LinkedList }` |
| `new LinkedList()` | Creates an empty list |
| `pushFront(v)` / `pushBack(v)` | Insert at the start / end |
| `popFront()` | Remove and return the first element |
| `get(index)` | Read element at `index` |
| `length` | Number of elements |
| `toArray()` | All values as `bigint[]` |
| `for (const x of list)` | Iteration |
| `close()` | Free memory |

Source code and other bindings: https://github.com/AhmetCinar1283/linked-list-lib

## License

MIT
