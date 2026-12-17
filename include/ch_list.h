#ifndef CH_LIST_H
#define CH_LIST_H
#include <stdbool.h>
#include <stddef.h>

struct ch_list_element;

typedef struct ch_list {
  struct ch_list_element *head_;
  struct ch_list_element *tail_;
  size_t size_;  
} ch_list;

typedef void (*ch_list_operation)(void* data, void* inout);
typedef int (*ch_list_match)(const void *value, const void *key);

/* Inicializuje prazdny zoznam. */
void ch_list_init(ch_list* list);
/* Uvolni vsetky prvky zoznamu; ulozene data neuvolnuje. */
void ch_list_cleanup(ch_list* list);

/* Prida hodnotu na koniec zoznamu; pri chybe vrati false. */
bool ch_list_push_back(ch_list* list, void* value);
/* Vlozi hodnotu na poziciu index (0 az size); pri chybe vrati false. */
bool ch_list_insert_at(ch_list* list, size_t index, void* value);

/* Odstrani prvok na pozicii index; data neuvolnuje. */
bool ch_list_remove_at(ch_list* list, size_t index);
/* Odstrani posledny prvok; pri prazdnom zozname vrati false. */
bool ch_list_pop(ch_list* list);

/* Ulozi do *output hodnotu na pozicii index. */
bool ch_list_get(const ch_list* list, size_t index, void** output);
/* Prepise hodnotu na pozicii index. */
bool ch_list_set(ch_list* list, size_t index, void* value);

/* Zavola operation(data, inout) pre kazdy prvok od zaciatku. */
void ch_list_for_each(const ch_list* list, ch_list_operation operation, void* inout);

/* Vrati prvu hodnotu, pre ktoru match(hodnota, key) je pravda, inak NULL. */
void *ch_list_find(const ch_list *list, ch_list_match match, const void *key);
/* Odstrani prvy prvok, pre ktory match vrati pravdu; data neuvolnuje. */
bool ch_list_remove(ch_list *list, ch_list_match match, const void *key);
/* Prida hodnotu na zaciatok zoznamu; pri chybe vrati false. */
bool ch_list_push_front(ch_list *list, void *value);
/* Pocet prvkov zoznamu; pre NULL vrati 0. */
size_t ch_list_size(const ch_list *list);

#endif