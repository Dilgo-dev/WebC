#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "router.h"

struct routes_t routes;

char *create_body(char *text, char *status) {
	char *response;

	response = malloc(strlen(text) + 9 + 75);
	sprintf(response, "HTTP/1.1 %s OK\r\nContent-Type: text/html\r\nContent-Length: %lu\r\n\r\n<body>%s</body>", status, strlen(text) + 9, text);
	return response;
}

void handler(char *method, char *path, void (*f)(struct request_t, int)) {
	routes.size += 1;
	routes.routes = realloc(routes.routes, sizeof(struct route_t) * routes.size);
	routes.routes[routes.size - 1].method = method;
	routes.routes[routes.size - 1].path = path;
	routes.routes[routes.size - 1].f = f;
	return;
}

int match_route(struct request_t request, int client_fd) {
	for (int i = 0; i < routes.size; i++) {
		if (!strcmp(request.method, routes.routes[i].method) && !strcmp(request.path, routes.routes[i].path)) {
			routes.routes[i].f(request, client_fd);
			return 1;
		}
	}
	return 0;
}
