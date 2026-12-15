export declare const LLStatus: {
  readonly OK: 0;
  readonly ERR_NULL: 1;
  readonly ERR_NOMEM: 2;
  readonly ERR_EMPTY: 3;
  readonly ERR_INDEX: 4;
};

export declare class LinkedListError extends Error {
  status: number;
  constructor(status: number, message: string);
}

export declare class LinkedList implements Iterable<bigint> {
  constructor();
  /** Belleği serbest bırakır. Birden fazla kez çağrılabilir. */
  close(): void;
  readonly length: number;
  pushFront(value: number | bigint): void;
  pushBack(value: number | bigint): void;
  popFront(): bigint;
  get(index: number): bigint;
  toArray(): bigint[];
  [Symbol.iterator](): Iterator<bigint>;
  toString(): string;
}

/** WebAssembly modülünü yükler; bir kez çağrılır. */
export declare function load(): Promise<{ LinkedList: typeof LinkedList }>;
