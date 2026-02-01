#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

char *find_header(char *header, struct linked_list_t *headers) {
	while (headers->next != NULL) {
		if (!strcmp(headers->key, header)) {
			return headers->value;
		}
		headers = headers->next;
	}
	return "";
}

struct linked_list_t *parse_headers(char *buffer) {
	struct linked_list_t *headers;
	char *header_in_buffer;
	char *token;
	char *seperator;

	seperator = " \r\n";
	header_in_buffer = strstr(buffer, "\n");
	headers = create_list();
	printf("Header in header: %s\n", header_in_buffer);

	token = strtok(header_in_buffer, seperator);
	while (token != NULL) {
		char *key;

		key = token;
		key[strlen(key) - 1] = '\0';
		token = strtok(NULL, seperator);
		create_node(key, token, &headers);
		token = strtok(NULL, seperator);
	}

	free(buffer);
	return headers;
}

struct request_t parse_request(char *buffer) {
	struct request_t request;
	char *token;
	char *buffercpy = malloc(strlen(buffer));

	strcpy(buffercpy, buffer);
	memset(&request, 0, sizeof(request));
	token = strtok(buffer, " \n");

	// Get Method
	request.method = token;
	token = strtok(NULL, " \n");

	// Get Path
	request.path = token;
	token = strtok(NULL, " \n");

	// Get Version
	request.http_version = token;

	request.headers = parse_headers(buffercpy);
	return request;
}
