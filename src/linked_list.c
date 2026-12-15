/*
 * linked_list.c — kütüphanenin içi. TODO'ları sen dolduracaksın.
 *
 * Testleri çalıştırmak için:   ./build.sh test
 * Başta testlerin çoğu FAIL verecek; her TODO'yu doldurdukça yeşile döner.
 */
#include "linked_list.h"

// master branch

#include <stdlib.h>

/*
 * ÖNEMLİ: Bu dosyada malloc/free yerine LL_MALLOC/LL_FREE kullan.
 * Normalde ikisi aynı şeydir. Testlerde ise sayaçlı sürümlerle değişir,
 * böylece test "kaç bellek ayrıldı, kaçı geri verildi" diye sayıp
 * sızıntı (memory leak) yakalayabilir.
 */
#ifdef LL_TEST_ALLOC
void *test_malloc(size_t size);
void test_free(void *ptr);
#define LL_MALLOC(size) test_malloc(size)
#define LL_FREE(ptr) test_free(ptr)
#else
#define LL_MALLOC(size) malloc(size)
#define LL_FREE(ptr) free(ptr)
#endif

/* Tek bir düğüm: bir değer + sonraki düğüme işaretçi. */
typedef struct Node
{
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
struct LinkedList
{
    Node *head;
    Node *tail;
    size_t length;
};

/**
 * @brief create new empty node
 *
 * @param value
 * @return node pointer
 */
static Node *create_node(int64_t value)
{
    Node *node = LL_MALLOC(sizeof(Node));
    if (node == NULL)
        return NULL;

    node->value = value;
    node->next = NULL;
    return node;
}

LinkedList *ll_create(void)
{
    LinkedList *list = LL_MALLOC(sizeof(LinkedList));
    if (list == NULL)
        return NULL;

    list->length = 0;
    list->head = NULL;
    list->tail = NULL;

    return list;
}

void ll_destroy(LinkedList *list)
{
    if (list != NULL)
    {
        Node *current_node = list->head;
        while (current_node != NULL)
        {
            Node *next_node = current_node->next;
            LL_FREE(current_node);
            current_node = next_node;
        }
        LL_FREE(list);
    }
}

ll_status ll_push_front(LinkedList *list, int64_t value)
{
    if (list == NULL)
        return LL_ERR_NULL;

    Node *node = create_node(value);
    if (node == NULL)
        return LL_ERR_NOMEM;

    if (list->head == NULL)
    {
        list->head = node;
        list->tail = node;
    }
    else
    {
        node->next = list->head;
        list->head = node;
    }
    list->length += 1;

    return LL_OK;
}

ll_status ll_push_back(LinkedList *list, int64_t value)
{
    if (list == NULL)
        return LL_ERR_NULL;

    Node *node = create_node(value);
    if (node == NULL)
        return LL_ERR_NOMEM;

    if (list->head == NULL)
        list->head = node;
    else
        list->tail->next = node;
    list->tail = node;
    list->length += 1;

    return LL_OK;
}

ll_status ll_pop_front(LinkedList *list, int64_t *out)
{
    /* TODO: baştaki düğümü çıkar, değerini *out'a yaz, düğümü serbest bırak.
     * İpucu: son elemanı çıkarınca liste boşalır — tail'e ne olmalı?
     * (Bu, linked list'lerde en klasik hatadır; bir test bunu yakalıyor.) */
    if (list == NULL || out == NULL)
    return LL_ERR_NULL;
    
    if (list->head == NULL)
    return LL_ERR_EMPTY;
    
    Node *old = list->head;
    *out = list->head->value;
    if (list->length == 1)
    {
        list->head = NULL;
        list->tail = NULL;
    }
    else
    {
        list->head = list->head->next;
    }

    list->length -= 1;
    LL_FREE(old);
    return LL_OK;
}

ll_status ll_get(const LinkedList *list, size_t index, int64_t *out)
{
    if (list == NULL || out == NULL)
        return LL_ERR_NULL;
    
    if (index >= list->length)
        return LL_ERR_INDEX;

    Node *current_node = list->head;
    for (size_t i = 0; i < index; i++)
    {
        current_node = current_node->next;
    }
    *out = current_node->value;
    return LL_OK;
}

size_t ll_length(const LinkedList *list)
{
    /* TODO */
    if (list == NULL)
        return 0;
    return list->length;
}

size_t ll_to_array(const LinkedList *list, int64_t *out, size_t capacity)
{
    /* TODO: baştan yürü, en fazla capacity eleman kopyala, kaç tane
     * kopyaladığını döndür. */
    if (list == NULL || out == NULL)
        return 0;

    size_t max_len = capacity > list->length ? list->length : capacity;

    Node *current_node = list->head;
    for (size_t i = 0; i < max_len; i++)
    {
        if (current_node == NULL)
            break;
        out[i] = current_node->value;
        current_node = current_node->next;
    }

    return max_len;
}

const char *ll_status_str(ll_status status)
{
    switch (status)
    {
    case LL_OK:
        return "LL_OK";
    case LL_ERR_NULL:
        return "LL_ERR_NULL";
    case LL_ERR_NOMEM:
        return "LL_ERR_NOMEM";
    case LL_ERR_EMPTY:
        return "LL_ERR_EMPTY";
    case LL_ERR_INDEX:
        return "LL_ERR_INDEX";
    }
    return "LL_ERR_UNKNOWN";
}
