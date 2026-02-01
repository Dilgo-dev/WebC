#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "http.h"

/* Reponse
GET / HTTP/1.1
Host: localhost:4242
User-Agent: curl/8.7.1
Accept: *
token: GET
token: /
token: HTTP/1.1
token: Host:
token: localhost:4242
token: User-Agent:
token: curl/8.7.1
token: Accept:
token: *
token:
*/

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

	print_list(headers);
	printf("===\nContent-Type: %s\n\n", find_header("Content-Types", headers));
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

int main(void) {
	int socket_fd, client_fd;
	char buffer[1024];
	char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 30\r\n\r\n<body>Hello Server in c</body>";
	socklen_t addr_size;
	struct sockaddr_in server_addr, client_addr;
	struct request_t request;

	socket_fd = socket(AF_INET, SOCK_STREAM, 0);

	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(4242);
	server_addr.sin_addr.s_addr = INADDR_ANY;

	bind(socket_fd, (struct sockaddr *) &server_addr, sizeof(server_addr));
	printf("Bind socket to port 4242\n");

	listen(socket_fd, 10);
	printf("Socket linsting on port 4242\n");

	addr_size = sizeof(client_addr);

	client_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &addr_size);
	printf("Client accepted !\n");

	recv(client_fd, buffer, sizeof(buffer) - 1, 0);

	request = parse_request(buffer);
	printf("Methode: %s\n", request.method);

	write(client_fd, &response, strlen(response));

	close(socket_fd);
	close(client_fd);
	printf("Socket successfuly closed\n");
	return 0;
}
