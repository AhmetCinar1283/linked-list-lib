#!/usr/bin/env bash
# Derleme betiği. Git Bash, Linux veya macOS'ta çalışır.
#
#   ./build.sh test      testleri derle ve çalıştır
#   ./build.sh example   örnek programı derle ve çalıştır
#   ./build.sh lib       paylaşımlı kütüphane (.dll/.so/.dylib) üret
#   ./build.sh wasm      WebAssembly derle (emsdk gerekir, bkz. build_wasm)
#   ./build.sh all       hepsi (varsayılan; wasm dahil değil)
#   ./build.sh clean     build/ klasörünü sil
#
# Bilerek Makefile/CMake kullanmadık: gcc komutlarını açıkça görmek için.
set -euo pipefail
cd "$(dirname "$0")"

CC="${CC:-gcc}"
# -std=c11      : C standardı
# -Wall -Wextra : uyarıları aç (uyarılar genelde gerçek hatadır)
# -Wpedantic    : standart dışı kodda uyar
# -g            : hata ayıklama bilgisi
# -Iinclude     : #include "linked_list.h" için klasör
CFLAGS="-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude"

case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) LIB="build/linked_list.dll";    EXE=".exe"; SANITIZE="" ;;
  Darwin)               LIB="build/liblinked_list.dylib"; EXE="";   SANITIZE="-fsanitize=address,undefined" ;;
  *)                    LIB="build/liblinked_list.so";    EXE="";   SANITIZE="-fsanitize=address,undefined" ;;
esac
# Not: Windows'taki MinGW gcc -fsanitize=address desteklemiyor. Onun yerine
# testler kendi bellek sayacını kullanıyor (bkz. tests/test_list.c).

mkdir -p build

build_lib() {
  echo "==> kutuphane: $LIB"
  # -shared : çalıştırılabilir değil, paylaşımlı kütüphane üret
  # -fPIC   : bellekte herhangi bir adrese yüklenebilen kod (Linux/macOS için gerekli)
  # -DLL_BUILD_DLL : header'daki LL_API'yi "dışa aktar" moduna alır (Windows)
  $CC $CFLAGS -O2 -shared -fPIC -DLL_BUILD_DLL src/linked_list.c -o "$LIB"
}

build_test() {
  echo "==> testler"
  # Testlerde kütüphaneyi DLL olarak değil, kaynak olarak doğrudan derliyoruz.
  # -DLL_TEST_ALLOC : malloc/free yerine sayaçlı sürümleri kullan
  $CC $CFLAGS $SANITIZE -DLL_TEST_ALLOC src/linked_list.c tests/test_list.c \
      -o "build/test_list$EXE"
  "./build/test_list$EXE"
}

build_example() {
  echo "==> ornek"
  $CC $CFLAGS src/linked_list.c examples/main.c -o "build/example$EXE"
  "./build/example$EXE"
}

build_wasm() {
  echo "==> webassembly"
  # emcc bulunamazsa emsdk ortamini yuklemeyi dene (EMSDK_DIR ile degistirilebilir)
  if ! command -v emcc >/dev/null 2>&1; then
    EMSDK_DIR="${EMSDK_DIR:-/c/Dev/tools/emsdk}"
    # emsdk betikleri "python" komutunu bulamazsa sessizce bos birakir
    export EMSDK_PYTHON="${EMSDK_PYTHON:-$(command -v python || command -v python3)}"
    # shellcheck disable=SC1091
    source "$EMSDK_DIR/emsdk_env.sh" >/dev/null 2>&1 || true
    command -v emcc >/dev/null 2>&1 || { echo "emcc bulunamadi (EMSDK_DIR=$EMSDK_DIR)"; exit 1; }
  fi
  mkdir -p bindings/js/linkedlist
  # EXPORTED_FUNCTIONS    : JS'ten cagrilabilecek C fonksiyonlari (basinda _ ile)
  # (int64_t <-> JavaScript BigInt: yeni emcc surumlerinde varsayilan)
  # MODULARIZE+EXPORT_ES6 : import ile kullanilan bir fabrika fonksiyonu uret
  # SINGLE_FILE           : .wasm'i JS icine gom; tek dosya, bundler sorunu yok
  # ALLOW_MEMORY_GROWTH   : bellek dolunca buyusun
  emcc -std=c11 -O2 -Iinclude src/linked_list.c \
    -o bindings/js/linkedlist/linked_list_wasm.js \
    -sEXPORTED_FUNCTIONS=_ll_create,_ll_destroy,_ll_push_front,_ll_push_back,_ll_pop_front,_ll_get,_ll_length,_ll_to_array,_ll_status_str,_malloc,_free \
    -sEXPORTED_RUNTIME_METHODS=getValue,setValue,UTF8ToString \
    -sMODULARIZE=1 -sEXPORT_ES6=1 -sSINGLE_FILE=1 \
    -sALLOW_MEMORY_GROWTH=1 -sENVIRONMENT=web,node
}

case "${1:-all}" in
  wasm)    build_wasm ;;
  lib)     build_lib ;;
  test)    build_test ;;
  example) build_example ;;
  all)     build_lib; build_test; build_example ;;
  clean)   rm -rf build ;;
  *)       echo "kullanim: $0 [lib|wasm|test|example|all|clean]"; exit 1 ;;
esac
