#ifndef PARSER_H
# define PARSER_H

# include "http.h"

char				*find_header(char *header, struct linked_list_t *headers);
struct linked_list_t	*parse_headers(char *buffer);
struct request_t		parse_request(char *buffer);

#endif
