#include <netdb.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

/* "127.1" needs no network, and only the system's resolver accepts it. */
int main(void) {
    struct addrinfo hints = {0}, *list = 0;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    CHECK(getaddrinfo("127.1", "443", &hints, &list) == 0 && list);
    struct sockaddr_in* in = (struct sockaddr_in*)list->ai_addr;
    CHECK(in->sin_addr.s_addr == htonl(INADDR_LOOPBACK) && in->sin_port == htons(443));
    char host[64], port[8];
    CHECK(getnameinfo(list->ai_addr, list->ai_addrlen, host, sizeof host, port, sizeof port, NI_NUMERICHOST | NI_NUMERICSERV) == 0);
    CHECK(!strcmp(host, "127.0.0.1") && !strcmp(port, "443"));
    freeaddrinfo(list);
    struct hostent* h = gethostbyname("127.1");
    CHECK(h && h->h_addrtype == AF_INET && h->h_length == 4);
    return 0;
}
