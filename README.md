# linked-list-lib

[![CI](https://github.com/AhmetCinar1283/linked-list-lib/actions/workflows/ci.yml/badge.svg)](https://github.com/AhmetCinar1283/linked-list-lib/actions/workflows/ci.yml)
[![npm](https://img.shields.io/npm/v/linked-list-wasm)](https://www.npmjs.com/package/linked-list-wasm)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

A small singly linked list written in C with a plain C API, built to be called
from other languages. One C core, several thin bindings.

> **Educational project.** Made to learn pointers, manual memory management and
> FFI. For real workloads, native lists and arrays are faster: a linked list
> scatters nodes across memory and every cross-language call has a cost.

| Language | Package | Status |
|---|---|---|
| C | this repo (`include/`, `src/`) | done |
| JavaScript / TypeScript (Node, browsers, bundlers) | [`linked-list-wasm`](https://www.npmjs.com/package/linked-list-wasm) | published, v0.1.0 |
| Python | `bindings/python` (ctypes) | works from source, not on PyPI yet |
| Go, Rust | | planned |

## Quick start

**JavaScript** (WebAssembly build, no native compiler needed):

```bash
npm install linked-list-wasm
```

```js
import { load } from "linked-list-wasm";

const { LinkedList } = await load();
const list = new LinkedList();
list.pushBack(10);
list.pushFront(5);
console.log(list.toArray()); // [5n, 10n]  (values are BigInt)
list.close();                // frees WebAssembly memory
```

**Python** (from a clone of this repo, needs `gcc`):

```bash
./build.sh lib
cd bindings/python
python example.py
```

```python
from linkedlist import LinkedList

lst = LinkedList()
lst.push_back(10)
lst.push_front(5)
print(lst, len(lst), lst[1])   # LinkedList([5, 10]) 2 10
lst.close()
```

**C**:

```c
#include "linked_list.h"

LinkedList *list = ll_create();
ll_push_back(list, 10);
ll_push_front(list, 5);

int64_t v;
if (ll_get(list, 1, &v) == LL_OK) { /* v == 10 */ }

ll_destroy(list);
```

## C API

| Function | Description |
|---|---|
| `ll_create()` / `ll_destroy(list)` | Create / free a list |
| `ll_push_front(list, v)` / `ll_push_back(list, v)` | Insert at the start / end |
| `ll_pop_front(list, &out)` | Remove the first element into `out` |
| `ll_get(list, index, &out)` | Read element at `index` |
| `ll_length(list)` | Number of elements |
| `ll_to_array(list, out, capacity)` | Copy values into a caller-owned array, returns count |
| `ll_status_str(status)` | Human-readable status message |

Functions that can fail return an `ll_status`: `LL_OK`, `LL_ERR_NULL`,
`LL_ERR_NOMEM`, `LL_ERR_EMPTY`, `LL_ERR_INDEX`. Passing `NULL` never crashes.

## Build and test

Requires `gcc` (or set `CC`). On Windows use Git Bash.

```bash
./build.sh test      # build and run the C tests
./build.sh example   # build and run examples/main.c
./build.sh lib       # shared library in build/ (.dll / .so / .dylib)
./build.sh wasm      # WebAssembly build (needs Emscripten, see below)
```

The WebAssembly build needs [emsdk](https://github.com/emscripten-core/emsdk).
`build.sh wasm` activates it from `EMSDK_DIR` if `emcc` is not on `PATH`.

## Design notes

Decisions worth explaining, since the point of the project is learning:

- **Opaque type.** `LinkedList` is only declared in the header; `Node` and the
  struct layout live in the `.c` file. Callers (and other languages) only hold a
  pointer, so the internals can change without breaking any binding.
- **Status codes instead of exceptions or `assert`.** Every failure is a
  return value with a stable number, so each binding can map it to its own
  error type (`LinkedListError` in Python and JS).
- **The allocating side frees.** `ll_create` / `ll_destroy` come as a pair, so a
  list is always freed by the same C runtime that allocated it. This matters
  across FFI, where a different language runtime must never call `free()` on it.
- **Fixed-width types.** `int64_t` and `size_t` instead of `int` and `long`,
  because `long` is 32-bit on Windows and 64-bit on Linux.
- **`ll_to_array` exists to cut FFI calls.** Reading `n` elements with `ll_get`
  costs `n` calls *and* walks the list from the head each time (`O(n²)`).
  One `ll_to_array` call copies everything in a single pass. The caller owns the
  output buffer, so no memory crosses the language boundary.
- **Leak detection without sanitizers.** The tests swap `malloc`/`free` for
  counting versions (`-DLL_TEST_ALLOC`) and fail if any node is left allocated.
  This works on MinGW, which has no AddressSanitizer. On Linux and macOS the
  tests additionally run with ASan and UBSan.
- **`tail` pointer.** `push_back` is `O(1)` instead of walking the whole list.

## Limitations

- Values are `int64_t` only (no generics, no arbitrary payloads).
- Singly linked: no `pop_back`, no insertion at an index, no removal by value.
- Not thread-safe.
- JavaScript returns `BigInt` because 64-bit integers do not fit in a `Number`.

## Roadmap

- [x] C core and tests
- [x] Python binding (ctypes)
- [x] WebAssembly build, npm package
- [x] CI on Linux, macOS, Windows
- [ ] `ll_remove`, `ll_reverse`
- [ ] PyPI package (wheels for each OS)
- [ ] Go and Rust bindings

## License

MIT, see [LICENSE](LICENSE).
