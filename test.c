#include <stdio.h>
#include "Server.h"
#include <unistd.h> //contains the read,write functions
#include <string.h>

void launch(struct Server *server){
    char buffer[30000]; // This is to store incoming requests' data , an empty buffer of size 30k
    int address_length = sizeof(server->address);
     char *hello =
                    "HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/html\r\n"
                    "Content-Length: 46\r\n"
                    "Connection: close\r\n"
                    "\r\n"
                    "<html>"
                    "<body>"
                    "<h1>Hello World!</h1>"
                    "</body>"
                    "</html>";
    int new_socket;
    while(1){
        
        printf("===== WAITING FOR CONNECTION =====\n");
        
        new_socket = accept(server->socket,(struct sockaddr *)&server->address,(socklen_t *)&address_length); // (accept the incoming socket connection requests address , client address which is stored, and what is the size of the address that is to be stored)
        read(new_socket,buffer,30000); // accepter
       printf("%s \n",buffer);
        write(new_socket,hello,strlen(hello)); //handler
        close(new_socket);
    }
    
}
int main(){
    struct Server server = server_constructor(AF_INET, SOCK_STREAM, 0, INADDR_ANY, 8080, 10,launch);
    
    server.launch(&server);
}