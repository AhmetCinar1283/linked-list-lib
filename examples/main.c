/*
 * Örnek kullanım. Kütüphaneyi kullanan biri gibi sadece header'daki
 * fonksiyonları kullanıyoruz; struct'ın içine erişemiyoruz.
 *
 * Çalıştır:  ./build.sh example
 */
#include <stdio.h>
#include <stdlib.h>

#include "linked_list.h"

/* Yazdırma kütüphanede değil, kullanan tarafta. */
static void print_list(const LinkedList *list) {
    size_t n = ll_length(list);
    if (n == 0) {
        printf("[]\n");
        return;
    }

    /* ll_get'i döngüde çağırmak O(n²) olurdu: her ll_get baştan yürür.
     * Bu yüzden hepsini tek seferde diziye alıyoruz. */
    int64_t *items = malloc(n * sizeof(int64_t));
    if (items == NULL) return;
    size_t copied = ll_to_array(list, items, n);

    printf("[");
    for (size_t i = 0; i < copied; i++) {
        printf(i == 0 ? "%lld" : " -> %lld", (long long)items[i]);
    }
    printf("]\n");

    free(items);
}

int main(void) {
    LinkedList *list = ll_create();
    if (list == NULL) {
        fprintf(stderr, "liste olusturulamadi\n");
        return 1;
    }

    ll_push_back(list, 10);
    ll_push_back(list, 20);
    ll_push_back(list, 30);
    ll_push_front(list, 5);
    ll_push_front(list, 1);

    print_list(list);
    printf("Length: %zu\n", ll_length(list));

    int64_t first;
    ll_status s = ll_pop_front(list, &first);
    printf("pop_front -> %s, deger: %lld\n", ll_status_str(s), (long long)first);
    print_list(list);

    ll_destroy(list);
    return 0;
}
