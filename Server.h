#include <sys/socket.h>
#include <netinet/in.h>

struct Server{
    int domain;
    int service;
    int protocol;
    u_long interface;
    int port;
    int backlog;

    struct sockaddr_in address;  //This uses IPv4 , for IPv6 use sockaddr_in6
    int socket;
    void(*launch)(struct Server *server); // Point to any function that takes in no arguements and returns nothing 
};

struct Server server_constructor(int domain,int service,int protocol,u_long interface,int port,int backlog, void(*launch)(struct Server *server));

