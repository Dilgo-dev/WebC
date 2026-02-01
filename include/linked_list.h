#ifndef LINKED_LIST_H
# define LINKED_LIST_H

# include <stdlib.h>

struct linked_list_t {
	char *key;
	char *value;
	struct linked_list_t *next;
};

void print_node(struct linked_list_t *node);
void print_list(struct linked_list_t *node);
void create_node(char *key, char *value, struct linked_list_t **list);
void free_list(struct linked_list_t *list);
struct linked_list_t *create_list(void);

#endif
