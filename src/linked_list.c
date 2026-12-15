/*
 * linked_list.c — kütüphanenin içi. TODO'ları sen dolduracaksın.
 *
 * Testleri çalıştırmak için:   ./build.sh test
 * Başta testlerin çoğu FAIL verecek; her TODO'yu doldurdukça yeşile döner.
 */
#include "linked_list.h"

#include <stdlib.h>

/*
 * ÖNEMLİ: Bu dosyada malloc/free yerine LL_MALLOC/LL_FREE kullan.
 * Normalde ikisi aynı şeydir. Testlerde ise sayaçlı sürümlerle değişir,
 * böylece test "kaç bellek ayrıldı, kaçı geri verildi" diye sayıp
 * sızıntı (memory leak) yakalayabilir.
 */
#ifdef LL_TEST_ALLOC
void *test_malloc(size_t size);
void  test_free(void *ptr);
#define LL_MALLOC(size) test_malloc(size)
#define LL_FREE(ptr)    test_free(ptr)
#else
#define LL_MALLOC(size) malloc(size)
#define LL_FREE(ptr)    free(ptr)
#endif

/* Tek bir düğüm: bir değer + sonraki düğüme işaretçi. */
typedef struct Node {
    int64_t value;
    struct Node *next;
} Node;

/*
 * Listenin kendisi. Dışarıdan görünmez (header'da sadece adı var).
 *
 *   head ──> [1] ──> [5] ──> [10] ──> NULL
 *                              ^
 *   tail ──────────────────────┘      length = 3
 *
 * Kural (invariant): her fonksiyon bittiğinde bu üçü tutarlı olmalı.
 *   - Liste boşsa: head == NULL, tail == NULL, length == 0
 *   - Değilse:     tail->next == NULL ve tail son düğüm
 */
struct LinkedList {
    Node  *head;
    Node  *tail;
    size_t length;
};

/* Yardımcı: yeni düğüm ayırır. static = sadece bu dosyadan görünür.
 * (Henüz kullanılmadığı için derleyici "defined but not used" uyarısı
 *  verebilir; push fonksiyonlarını yazınca kaybolur.) */
static Node *create_node(int64_t value) {
    Node *node = LL_MALLOC(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->value = value;
    node->next = NULL;
    return node;
}

LinkedList *ll_create(void) {
    /* TODO: LinkedList için bellek ayır (LL_MALLOC), alanları boş listeye
     * göre ayarla, döndür. malloc NULL dönerse NULL döndür. */
    return NULL;
}

void ll_destroy(LinkedList *list) {
    /* TODO: önce tüm düğümleri, sonra listenin kendisini serbest bırak.
     * İpucu: bir düğümü free ettikten sonra node->next'e erişemezsin.
     * NULL verilirse hiçbir şey yapma. */
    (void)list;
}

ll_status ll_push_front(LinkedList *list, int64_t value) {
    /* TODO: yeni düğüm başa gelecek.
     * İpucu: liste boşken ekleme yapınca tail ne olmalı? */
    (void)list;
    (void)value;
    return LL_OK;
}

ll_status ll_push_back(LinkedList *list, int64_t value) {
    /* TODO: tail sayesinde sonuna kadar yürümeye gerek yok.
     * İpucu: boş liste ayrı bir durum. */
    (void)list;
    (void)value;
    return LL_OK;
}

ll_status ll_pop_front(LinkedList *list, int64_t *out) {
    /* TODO: baştaki düğümü çıkar, değerini *out'a yaz, düğümü serbest bırak.
     * İpucu: son elemanı çıkarınca liste boşalır — tail'e ne olmalı?
     * (Bu, linked list'lerde en klasik hatadır; bir test bunu yakalıyor.) */
    (void)list;
    (void)out;
    return LL_OK;
}

ll_status ll_get(const LinkedList *list, size_t index, int64_t *out) {
    /* TODO: head'den başlayıp index kadar ilerle.
     * Not: bu O(n). Array'de aynı iş O(1) — farkın özü bu. */
    (void)list;
    (void)index;
    (void)out;
    return LL_OK;
}

size_t ll_length(const LinkedList *list) {
    /* TODO */
    (void)list;
    return 0;
}

size_t ll_to_array(const LinkedList *list, int64_t *out, size_t capacity) {
    /* TODO: baştan yürü, en fazla capacity eleman kopyala, kaç tane
     * kopyaladığını döndür. */
    (void)list;
    (void)out;
    (void)capacity;
    return 0;
}

const char *ll_status_str(ll_status status) {
    switch (status) {
        case LL_OK:        return "LL_OK";
        case LL_ERR_NULL:  return "LL_ERR_NULL";
        case LL_ERR_NOMEM: return "LL_ERR_NOMEM";
        case LL_ERR_EMPTY: return "LL_ERR_EMPTY";
        case LL_ERR_INDEX: return "LL_ERR_INDEX";
    }
    return "LL_ERR_UNKNOWN";
}
