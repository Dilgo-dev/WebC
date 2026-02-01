#ifndef ROUTER_H
# define ROUTER_H

# include "http.h"

struct route_t {
	char *method;
	char *path;
	void (*f)(struct request_t, int);
};

struct routes_t {
	struct route_t *routes;
	int size;
};

extern struct routes_t routes;

char	*create_body(char *text, char *status);
void	handler(char *method, char *path, void (*f)(struct request_t, int));
int		match_route(struct request_t request, int client_fd);

#endif
