#ifndef HTTP_H
# define HTTP_H

# include "linked_list.h"

struct request_t {
	char *method;
	char *path;
	char *http_version;
	struct linked_list_t *headers;
};

#endif
