/*
 * linked_list.h — kütüphanenin "dış yüzü" (public API).
 *
 * Bu dosya bir sözleşmedir: Python, Go, Rust, JS... hangi dil kullanırsa
 * kullansın sadece buradaki fonksiyonları görür. Struct'ların içi
 * src/linked_list.c içinde gizlidir.
 */
#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>  /* size_t  */
#include <stdint.h>  /* int64_t */

/*
 * LL_API: fonksiyonun derlenmiş kütüphaneden (.dll / .so / .dylib)
 * dışarıya açılmasını sağlar.
 *  - Windows'ta DLL'den fonksiyon dışa vermek için __declspec(dllexport) gerekir.
 *    LL_BUILD_DLL sadece DLL'i derlerken tanımlanır (build.sh yapıyor).
 *  - Linux/macOS'ta varsayılan zaten "görünür", attribute sadece açık olsun diye.
 */
#if defined(_WIN32)
  #if defined(LL_BUILD_DLL)
    #define LL_API __declspec(dllexport)
  #else
    #define LL_API
  #endif
#elif defined(__GNUC__) || defined(__clang__)
  #define LL_API __attribute__((visibility("default")))
#else
  #define LL_API
#endif

/*
 * C++ derleyicisi fonksiyon isimlerini "süsler" (name mangling).
 * extern "C" bunu kapatır; böylece isimler her dilden aynı görünür.
 * (React Native'e geldiğimizde C++ tarafından çağıracağız.)
 */
#ifdef __cplusplus
extern "C" {
#endif

/*
 * Opak tip: dışarıdaki kod LinkedList'in içinde ne olduğunu bilmez,
 * sadece pointer'ını taşır. İçeriği değiştirsek bile bağlayıcılar (bindings)
 * bozulmaz.
 */
typedef struct LinkedList LinkedList;

/*
 * Her fonksiyon başarılı/başarısız durumunu bu kodlarla bildirir.
 * Sayısal değerler sabit: diğer dillerdeki bağlayıcılar bu sayılara güvenecek,
 * o yüzden mevcut değerleri ASLA değiştirme, sadece sona yenisini ekle.
 */
typedef enum {
    LL_OK        = 0,
    LL_ERR_NULL  = 1,  /* list veya out pointer'ı NULL verildi   */
    LL_ERR_NOMEM = 2,  /* malloc başarısız oldu                    */
    LL_ERR_EMPTY = 3,  /* boş listeden eleman çıkarılmaya çalışıldı */
    LL_ERR_INDEX = 4   /* index >= length                          */
} ll_status;

/* Boş bir liste oluşturur. Bellek yetmezse NULL döner.
 * Dönen liste işi bitince ll_destroy ile serbest bırakılmalıdır. */
LL_API LinkedList *ll_create(void);

/* Listeyi ve tüm düğümlerini serbest bırakır. NULL verilirse hiçbir şey yapmaz. */
LL_API void ll_destroy(LinkedList *list);

/* Başa ekler. */
LL_API ll_status ll_push_front(LinkedList *list, int64_t value);

/* Sona ekler. tail sayesinde O(1) olmalı. */
LL_API ll_status ll_push_back(LinkedList *list, int64_t value);

/* Baştaki elemanı çıkarır ve değerini *out'a yazar.
 * Liste boşsa LL_ERR_EMPTY, out NULL ise LL_ERR_NULL. */
LL_API ll_status ll_pop_front(LinkedList *list, int64_t *out);

/* index'teki değeri *out'a yazar (0'dan başlar). Listeyi değiştirmez. */
LL_API ll_status ll_get(const LinkedList *list, size_t index, int64_t *out);

/* Eleman sayısı. list NULL ise 0. O(1) olmalı. */
LL_API size_t ll_length(const LinkedList *list);

/*
 * Listeyi baştan sona out dizisine kopyalar; en fazla capacity eleman.
 * Kopyalanan eleman sayısını döner. list veya out NULL ise 0.
 *
 * Neden var? Diller arası her çağrının bir maliyeti var. Python'dan
 * ll_get'i 1000 kez çağırmak yerine bunu 1 kez çağırırız.
 */
LL_API size_t ll_to_array(const LinkedList *list, int64_t *out, size_t capacity);

/* Durum kodunun okunabilir açıklaması (örn. "LL_ERR_EMPTY"). */
LL_API const char *ll_status_str(ll_status status);

#ifdef __cplusplus
}
#endif

#endif /* LINKED_LIST_H */
