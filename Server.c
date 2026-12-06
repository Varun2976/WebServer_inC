#include "Server.h"

struct Server server_constructor(int domain,int service,int protocol,u_long interface,int port,int backlog, void(*launch)(void))

struct Server server_constructor(int domain,int service,int protocol,u_long interface,int port,int backlog, void(*launch)(void))
{
    struct Server server;
    server.domain = domain;
    server.service = service;
    server.protocol = protocol;
    server.interface = interface;
    server.port = port;
    server.backlog = backlog;

    server.address.sin_family = domain; //tells what kind of network
    server.address.sin_port = htons(port);//tells which port it will run on
    sever.address.sin_addr.s_addr = htonl(interface); // tells which ip address

    server.socket = socket(domain,service,protocol) //socket creation

    return server;
}