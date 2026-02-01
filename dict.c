#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "http.h"

void print_node(struct dict_t *node) {
	printf("Key: %s = Value: %s\n", node->key, node->value);
}

void create_node(char *key, char *value, struct dict_t **dict) {
	struct dict_t *node;
	struct dict_t *cart = *dict;

	node = malloc(sizeof(*node));
	node->key = key;
	node->value = value;
	node->next = *dict;
	*dict = node;
	return;
}

void free_dict(struct dict_t *dict) {
	struct dict_t *cart = dict;
	struct dict_t *next = dict->next;
	
	while (next != NULL) {
		free(cart);
		cart = next;
		next = next->next;
	};
	free(cart);
	return;
}

struct dict_t *create_dict(void) {
	struct dict_t *dict;

	dict = malloc(sizeof(*dict));
	dict->key = NULL;
	dict->value = NULL;
	dict->next = NULL;
	return dict;
}
