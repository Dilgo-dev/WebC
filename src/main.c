#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "parser.h"
#include "router.h"

void getmain(struct request_t req, int res) {
	char *response;

	printf("METHODE IN THE HANDLER: %s", req.method);
	response = create_body("Welcome to C but in the homepage !", "200");
	write(res, response, strlen(response));
	free(response);
	return;
}

int main(void) {
	int socket_fd, client_fd;
	char buffer[1024];
	char *response;
	socklen_t addr_size;
	struct sockaddr_in server_addr, client_addr;
	struct request_t request;

	routes.routes = NULL;
	routes.size = 0;
	handler("GET", "/", &getmain);

	socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int));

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

	if (!match_route(request, client_fd)) {
		response = create_body("Ressource not found !", "404");
		write(client_fd, response, strlen(response));
		free(response);
	}

	printf("Buffer: %s\n", buffer);

	close(socket_fd);
	close(client_fd);
	printf("Socket successfuly closed\n");
	return 0;
}
