#include "Server.h"
#include <stdio.h>
#include <stdlib.h>

struct Server server_constructor(int domain,int service,int protocol,u_long interface,int port,int backlog, void(*launch)(struct Server *server))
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
    server.address.sin_addr.s_addr = htonl(interface); // tells which ip address

    server.socket = socket(domain,service,protocol); //socket creation

    if(server.socket < 0){
        perror("Failed to create socket...\n");
        exit(1);
    }
    if((bind(server.socket,(struct sockaddr *)&server.address,sizeof(server.address))) < 0){
        perror("Failed to bind socket...\n");
        exit(1);
    }
    if((listen(server.socket,server.backlog)) < 0){
        perror("Failed to start listening... \n");
    }

    server.launch = launch;

    return server;
}