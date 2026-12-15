/*
 * test_list.c — kütüphanenin testleri.
 *
 * Çalıştır:  ./build.sh test
 *
 * Bellek sızıntısı kontrolü: linked_list.c, LL_TEST_ALLOC ile derlendiğinde
 * malloc/free yerine aşağıdaki test_malloc/test_free'yi kullanır. Biz de
 * her testten önce ve sonra "kaç blok hâlâ ayrılı" diye sayarız.
 */
#include <stdio.h>
#include <stdlib.h>

#include "linked_list.h"

/* ---- sayaçlı malloc/free ---- */

static long live_allocs = 0;

void *test_malloc(size_t size) {
    void *p = malloc(size);
    if (p != NULL) live_allocs++;
    return p;
}

void test_free(void *ptr) {
    if (ptr != NULL) live_allocs--;
    free(ptr);
}

/* ---- minik test çatısı ---- */

static int checks = 0;
static int failures = 0;

#define FAIL_MSG(msg) \
    printf("    FAIL %s:%d: %s\n", __FILE__, __LINE__, msg)

/* Koşul yanlışsa hata say, devam et. */
#define CHECK(cond) do { \
    checks++; \
    if (!(cond)) { failures++; FAIL_MSG(#cond); } \
} while (0)

/* Koşul yanlışsa hata say ve testi bitir (devam etmek anlamsızsa). */
#define REQUIRE(cond) do { \
    checks++; \
    if (!(cond)) { failures++; FAIL_MSG(#cond " (test durduruldu)"); return; } \
} while (0)

/* list[index] == expected mi? Değilse gerçekte ne geldiğini de yazar. */
#define CHECK_GET(list, index, expected) do { \
    int64_t v_ = -999; \
    ll_status s_ = ll_get((list), (index), &v_); \
    checks++; \
    if (s_ != LL_OK || v_ != (expected)) { \
        failures++; \
        printf("    FAIL %s:%d: ll_get(%d) beklenen %lld, gelen %lld (%s)\n", \
               __FILE__, __LINE__, (int)(index), (long long)(expected), \
               (long long)v_, ll_status_str(s_)); \
    } \
} while (0)

static void run_test(const char *name, void (*fn)(void)) {
    long allocs_before = live_allocs;
    int failures_before = failures;

    printf("  %s\n", name);
    fn();

    /* Sadece test kendi içinde geçtiyse sızıntıya bak; yoksa gürültü olur. */
    if (failures == failures_before && live_allocs != allocs_before) {
        failures++;
        printf("    FAIL bellek sizintisi: %ld blok serbest birakilmadi\n",
               live_allocs - allocs_before);
    }
}

#define RUN(fn) run_test(#fn, fn)

/* ---- testler ---- */

static void test_create_is_empty(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    CHECK(ll_length(list) == 0);
    ll_destroy(list);
}

static void test_push_back_keeps_order(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    CHECK(ll_push_back(list, 10) == LL_OK);
    CHECK(ll_push_back(list, 20) == LL_OK);
    CHECK(ll_push_back(list, 30) == LL_OK);
    CHECK(ll_length(list) == 3);
    CHECK_GET(list, 0, 10);
    CHECK_GET(list, 1, 20);
    CHECK_GET(list, 2, 30);
    ll_destroy(list);
}

static void test_push_front_reverses_order(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    CHECK(ll_push_front(list, 1) == LL_OK);
    CHECK(ll_push_front(list, 2) == LL_OK);
    CHECK(ll_push_front(list, 3) == LL_OK);
    CHECK(ll_length(list) == 3);
    CHECK_GET(list, 0, 3);
    CHECK_GET(list, 1, 2);
    CHECK_GET(list, 2, 1);
    ll_destroy(list);
}

/* İlk konuştuğumuz main() örneği. */
static void test_mixed_push(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    ll_push_back(list, 10);
    ll_push_back(list, 20);
    ll_push_back(list, 30);
    ll_push_front(list, 5);
    ll_push_front(list, 1);
    CHECK(ll_length(list) == 5);
    CHECK_GET(list, 0, 1);
    CHECK_GET(list, 1, 5);
    CHECK_GET(list, 2, 10);
    CHECK_GET(list, 3, 20);
    CHECK_GET(list, 4, 30);
    ll_destroy(list);
}

/* push_front ile başlayıp push_back yapmak: tail doğru ayarlanmış mı? */
static void test_push_front_then_back(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    ll_push_front(list, 1);
    ll_push_back(list, 2);
    CHECK(ll_length(list) == 2);
    CHECK_GET(list, 0, 1);
    CHECK_GET(list, 1, 2);
    ll_destroy(list);
}

static void test_pop_front(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    ll_push_back(list, 7);
    ll_push_back(list, 8);

    int64_t v = 0;
    CHECK(ll_pop_front(list, &v) == LL_OK);
    CHECK(v == 7);
    CHECK(ll_length(list) == 1);

    CHECK(ll_pop_front(list, &v) == LL_OK);
    CHECK(v == 8);
    CHECK(ll_length(list) == 0);

    CHECK(ll_pop_front(list, &v) == LL_ERR_EMPTY);
    ll_destroy(list);
}

/* Klasik hata: son elemanı çıkarınca tail eski (silinmiş) düğümü gösterir. */
static void test_pop_to_empty_then_push_back(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    int64_t v = 0;
    ll_push_back(list, 1);
    CHECK(ll_pop_front(list, &v) == LL_OK);
    CHECK(ll_push_back(list, 2) == LL_OK);
    CHECK(ll_length(list) == 1);
    CHECK_GET(list, 0, 2);
    ll_destroy(list);
}

static void test_get_out_of_range(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    int64_t v = 0;
    CHECK(ll_get(list, 0, &v) == LL_ERR_INDEX);   /* boş liste */
    ll_push_back(list, 42);
    CHECK(ll_get(list, 1, &v) == LL_ERR_INDEX);   /* index == length */
    CHECK(ll_get(list, 999, &v) == LL_ERR_INDEX);
    ll_destroy(list);
}

static void test_to_array(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    for (int64_t i = 1; i <= 5; i++) ll_push_back(list, i * 10);

    int64_t buf[8] = {0};
    CHECK(ll_to_array(list, buf, 8) == 5);
    CHECK(buf[0] == 10 && buf[4] == 50);

    int64_t small[2] = {0};
    CHECK(ll_to_array(list, small, 2) == 2);   /* capacity'yi aşmamalı */
    CHECK(small[0] == 10 && small[1] == 20);

    ll_destroy(list);
}

/* Diğer dillerden yanlış kullanım gelebilir: çökmemeli, hata kodu dönmeli. */
static void test_null_safety(void) {
    int64_t v = 0;
    CHECK(ll_length(NULL) == 0);
    CHECK(ll_push_front(NULL, 1) == LL_ERR_NULL);
    CHECK(ll_push_back(NULL, 1) == LL_ERR_NULL);
    CHECK(ll_pop_front(NULL, &v) == LL_ERR_NULL);
    CHECK(ll_get(NULL, 0, &v) == LL_ERR_NULL);
    CHECK(ll_to_array(NULL, &v, 1) == 0);
    ll_destroy(NULL);  /* çökmemesi yeterli */

    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    ll_push_back(list, 1);
    CHECK(ll_pop_front(list, NULL) == LL_ERR_NULL);
    CHECK(ll_get(list, 0, NULL) == LL_ERR_NULL);
    CHECK(ll_length(list) == 1);  /* hata verince liste değişmemeli */
    ll_destroy(list);
}

/* Çok eleman: destroy hepsini serbest bırakıyor mu? (sızıntı sayacı bakar) */
static void test_many_elements(void) {
    LinkedList *list = ll_create();
    REQUIRE(list != NULL);
    int push_errors = 0;
    for (int64_t i = 0; i < 100000; i++) {
        if (ll_push_back(list, i) != LL_OK) push_errors++;
    }
    CHECK(push_errors == 0);
    CHECK(ll_length(list) == 100000);
    CHECK_GET(list, 99999, 99999);
    ll_destroy(list);
}

int main(void) {
    /* Çıktıyı tamponlama: program bir testte çökerse (segfault), hangi
     * testte çöktüğü ekranda kalsın. Pointer hatalarında bu sık olur. */
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("linked_list testleri\n");

    RUN(test_create_is_empty);
    RUN(test_push_back_keeps_order);
    RUN(test_push_front_reverses_order);
    RUN(test_mixed_push);
    RUN(test_push_front_then_back);
    RUN(test_pop_front);
    RUN(test_pop_to_empty_then_push_back);
    RUN(test_get_out_of_range);
    RUN(test_to_array);
    RUN(test_null_safety);
    RUN(test_many_elements);

    printf("\n%d kontrol, %d hata\n", checks, failures);
    if (failures == 0) printf("TUM TESTLER GECTI\n");
    return failures == 0 ? 0 : 1;
}
