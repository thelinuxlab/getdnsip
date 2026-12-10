#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main(int argc, char **argv) {

	if (argc < 2) {
		printf("Usage: ./gethostip example.com\n");
		exit(1);
	}
	const char *hostname = argv[1];
	const char *port = "443";

	struct addrinfo hints;
	struct addrinfo *result;
	struct addrinfo *current;

	/* Initialize the Hints structure */
	memset(&hints, 0, sizeof(hints));

	/* Accept IPv4 and IPv6 */
	hints.ai_family = AF_UNSPEC;

	/* Request TCP-Compactible address */
	hints.ai_socktype = SOCK_STREAM;
	printf("Resolving: %s\n", hostname);

	/* Request hostname resolution from glibc */
	int status = getaddrinfo(hostname, port, &hints, &result);
	if (status != 0) {
		fprintf(stderr, "Resolution failed: %s\n", gai_strerror(status));
		return 1;
	}

	/* Iterate through the returned address */
	for (current = result; current != NULL; current->ai_next) {
		char ip[INET6_ADDRSTRLEN];
		void *address;
		if (current->ai_family == AF_INET) {
			struct sockaddr_in *ipv4 = (struct sockaddr_in *)current->ai_addr;

			address = &ipv4->sin_addr;
			inet_ntop(AF_INET, address, ip, sizeof(ip));

			printf("IPV4: %s\n", ip);
		} else if (current->ai_family == AF_INET6) {
			struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *)current->ai_addr;
			address = &ipv6->sin6_addr;
			inet_ntop(AF_INET6, address, ip, sizeof(ip));
			printf("IPV6: %s\n", ip);
		}
	}


	/* Release allocated address information */
	freeaddrinfo(result);
	return 0;
}
