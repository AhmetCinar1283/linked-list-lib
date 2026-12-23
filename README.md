# linked-list-lib

Small educational singly linked list library written in C, designed to be
easy to call from other languages (Python, Go, Rust, WebAssembly) through a
plain C API.

> **Educational project.** It is built to learn pointers, memory management and
> FFI. For real work, native lists/arrays are faster.

## Features

- Opaque `LinkedList` type, `ll_` prefixed functions, `int64_t` values
- `push_front`, `push_back`, `pop_front`, `get`, `length`, `to_array`
- Status codes instead of crashes on `NULL`, empty list or bad index
- Leak-checking test suite (no external dependencies)

## Build and test

Requires `gcc`.

```bash
./build.sh test      # build and run tests
./build.sh example   # build and run examples/main.c
./build.sh lib       # build shared library into build/ (.dll / .so / .dylib)
```

## Usage (C)

```c
#include "linked_list.h"

LinkedList *list = ll_create();
ll_push_back(list, 10);
ll_push_front(list, 5);

int64_t v;
if (ll_get(list, 1, &v) == LL_OK) { /* v == 10 */ }

ll_destroy(list);
```

## API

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
`LL_ERR_NOMEM`, `LL_ERR_EMPTY`, `LL_ERR_INDEX`.

## Roadmap

- [x] C core and tests
- [ ] Python binding (ctypes)
- [ ] Go and Rust bindings
- [ ] WebAssembly build, npm package (Node, React, Next.js)
- [ ] PyPI package

## License

MIT, see [LICENSE](LICENSE).
