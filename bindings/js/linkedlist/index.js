import createModule from "./linked_list_wasm.js";

// ll_status degerleri (include/linked_list.h ile ayni)
export const LLStatus = Object.freeze({
  OK: 0,
  ERR_NULL: 1,
  ERR_NOMEM: 2,
  ERR_EMPTY: 3,
  ERR_INDEX: 4,
});

export class LinkedListError extends Error {
  constructor(status, message) {
    super(`${message} (kod: ${status})`);
    this.name = "LinkedListError";
    this.status = status;
  }
}

/**
 * WebAssembly modulunu yukler. Bir kez cagrilir, sonra LinkedList uretilir:
 *   const { LinkedList } = await load();
 */
export async function load() {
  const M = await createModule();

  const create = M._ll_create;
  const destroy = M._ll_destroy;

  function check(status) {
    if (status !== LLStatus.OK) {
      const msg = M.UTF8ToString(M._ll_status_str(status));
      throw new LinkedListError(status, msg);
    }
  }

  // Degerler int64_t oldugu icin JS tarafinda BigInt; number da kabul edilir.
  const big = (v) => BigInt(v);

  class LinkedList {
    #handle;

    constructor() {
      this.#handle = create();
      if (!this.#handle) throw new Error("ll_create bellek ayiramadi (NULL dondu)");
    }

    /** Belleği serbest birakir. Birden fazla cagrilabilir. */
    close() {
      if (this.#handle) {
        destroy(this.#handle);
        this.#handle = 0;
      }
    }

    get length() {
      return this.#handle ? M._ll_length(this.#handle) : 0;
    }

    pushFront(value) {
      check(M._ll_push_front(this.#handle, big(value)));
    }

    pushBack(value) {
      check(M._ll_push_back(this.#handle, big(value)));
    }

    // C'deki "int64_t *out" icin wasm belleginde 8 bayt ayirip adresini veriyoruz.
    #withOut(fn) {
      const ptr = M._malloc(8);
      try {
        fn(ptr);
        return M.getValue(ptr, "i64");
      } finally {
        M._free(ptr);
      }
    }

    popFront() {
      return this.#withOut((p) => check(M._ll_pop_front(this.#handle, p)));
    }

    get(index) {
      return this.#withOut((p) => check(M._ll_get(this.#handle, index, p)));
    }

    toArray() {
      const n = this.length;
      if (n === 0) return [];
      const ptr = M._malloc(n * 8);
      try {
        const copied = M._ll_to_array(this.#handle, ptr, n);
        const out = new Array(copied);
        for (let i = 0; i < copied; i++) out[i] = M.getValue(ptr + i * 8, "i64");
        return out;
      } finally {
        M._free(ptr);
      }
    }

    [Symbol.iterator]() {
      return this.toArray()[Symbol.iterator]();
    }

    toString() {
      return `LinkedList([${this.toArray().join(", ")}])`;
    }
  }

  return { LinkedList };
}
