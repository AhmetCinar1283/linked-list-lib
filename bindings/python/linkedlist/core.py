import ctypes
import os
import sys
from ctypes import POINTER, byref, c_char_p, c_int, c_int64, c_size_t, c_void_p
from enum import IntEnum
from pathlib import Path


class LLStatus(IntEnum):
    LL_OK = 0
    LL_ERR_NULL = 1
    LL_ERR_NOMEM = 2
    LL_ERR_EMPTY = 3
    LL_ERR_INDEX = 4


class LinkedListError(RuntimeError):
    def __init__(self, status: int, message: str):
        self.status = status
        super().__init__(f"{message} (kod: {status})")


def _load_library() -> ctypes.CDLL:
    # core.py -> linkedlist -> python -> bindings -> ana_dizin
    base_dir = Path(__file__).resolve().parents[3]
    # Dosya adı build.sh ile aynı kuralı izler
    if sys.platform == "win32":
        lib_name = "linked_list.dll"
    elif sys.platform == "darwin":
        lib_name = "liblinked_list.dylib"
    else:
        lib_name = "liblinked_list.so"
    dll_path = base_dir / "build" / lib_name

    if not dll_path.is_file():
        raise FileNotFoundError(f"DLL bulunamadı: {dll_path}")

    if hasattr(os, "add_dll_directory"):
        os.add_dll_directory(str(dll_path.parent))

    lib = ctypes.CDLL(str(dll_path))

    # --- Fonksiyon imzaları ---
    lib.ll_create.argtypes = []
    lib.ll_create.restype = c_void_p

    lib.ll_destroy.argtypes = [c_void_p]
    lib.ll_destroy.restype = None

    lib.ll_push_front.argtypes = [c_void_p, c_int64]
    lib.ll_push_front.restype = c_int

    lib.ll_push_back.argtypes = [c_void_p, c_int64]
    lib.ll_push_back.restype = c_int

    lib.ll_pop_front.argtypes = [c_void_p, POINTER(c_int64)]
    lib.ll_pop_front.restype = c_int

    lib.ll_get.argtypes = [c_void_p, c_size_t, POINTER(c_int64)]
    lib.ll_get.restype = c_int

    lib.ll_length.argtypes = [c_void_p]
    lib.ll_length.restype = c_size_t

    lib.ll_to_array.argtypes = [c_void_p, POINTER(c_int64), c_size_t]
    lib.ll_to_array.restype = c_size_t

    lib.ll_status_str.argtypes = [c_int]
    lib.ll_status_str.restype = c_char_p

    return lib


_lib = _load_library()


def _check_status(status: int) -> None:
    if status != LLStatus.LL_OK:
        raw_msg = _lib.ll_status_str(status)
        msg = raw_msg.decode("utf-8", errors="replace") if raw_msg else "Bilinmeyen hata"
        raise LinkedListError(status, msg)


class LinkedList:
    def __init__(self) -> None:
        ptr = _lib.ll_create()
        if not ptr:
            raise MemoryError("ll_create bellek ayıramadı (NULL döndü)")
        self._handle: c_void_p | None = ptr

    def __del__(self) -> None:
        self.close()

    def close(self) -> None:
        if self._handle:
            _lib.ll_destroy(self._handle)
            self._handle = None

    def __len__(self) -> int:
        if not self._handle:
            return 0
        return int(_lib.ll_length(self._handle))

    def push_front(self, value: int) -> None:
        _check_status(_lib.ll_push_front(self._handle, c_int64(value)))

    def push_back(self, value: int) -> None:
        _check_status(_lib.ll_push_back(self._handle, c_int64(value)))

    def pop_front(self) -> int:
        out = c_int64()
        _check_status(_lib.ll_pop_front(self._handle, byref(out)))
        return int(out.value)

    def get(self, index: int) -> int:
        out = c_int64()
        _check_status(_lib.ll_get(self._handle, c_size_t(index), byref(out)))
        return int(out.value)

    def to_list(self) -> list[int]:
        length = len(self)
        if length == 0:
            return []
        buf = (c_int64 * length)()
        copied = _lib.ll_to_array(self._handle, buf, c_size_t(length))
        return [int(buf[i]) for i in range(copied)]

    def __getitem__(self, key: int) -> int:
        return self.get(key)

    def __iter__(self):
        return iter(self.to_list())

    def __repr__(self):
        return f"LinkedList({self.to_list()})"


if __name__ == "__main__":
    lst = LinkedList()
    try:
        lst.push_back(10)
        lst.push_back(20)
        lst.push_front(5)
        print("Uzunluk:", len(lst))
        print("İndeks 1:", lst.get(1))
        print("Dizi:", lst.to_list())
        print("Çıkarılan:", lst.pop_front())
        print("Kalan dizi:", lst.to_list())
    finally:
        lst.close()