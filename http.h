#ifndef HTTP_H
# define HTTP_H

struct dict_t {
	char *key;
	char *value;
	struct dict_t *next;
};

struct request_t {
	char *method;
	char *path;
	char *http_version;
	struct dict_t *headers;
};

#endif
