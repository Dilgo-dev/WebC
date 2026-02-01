#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linked_list.h"

void print_node(struct linked_list_t *node) {
	printf("%s: %s\n", node->key, node->value);
}

void print_list(struct linked_list_t *node) {
	while (node->next != NULL) {
		print_node(node);
		node = node->next;
	}
}

void create_node(char *key, char *value, struct linked_list_t **list) {
	struct linked_list_t *node;

	node = malloc(sizeof(*node));
	node->key = key;
	node->value = value;
	node->next = *list;
	*list = node;
	return;
}

void free_list(struct linked_list_t *list) {
	struct linked_list_t *cart = list;
	struct linked_list_t *next = list->next;

	while (next != NULL) {
		free(cart);
		cart = next;
		next = next->next;
	};
	free(cart);
	return;
}

struct linked_list_t *create_list(void) {
	struct linked_list_t *list;

	list = malloc(sizeof(*list));
	list->key = NULL;
	list->value = NULL;
	list->next = NULL;
	return list;
}
