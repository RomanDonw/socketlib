#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "socket.h"
#include "dynamicbytearray.h"

#define METHOD_MAX_LENGTH 7

Socket s;

void on_exit()
{
    printf("HTTP server stopped.");
    socket_close(s);
}

int main(void)
{
    DBYTEARRAY *testarr = dbytearray_new(5);
    for (int i = 0; i < 5; i++) *(testarr->data + i) = i;

    DBYTEARRAY *insertablearr = dbytearray_new(2);
    *(insertablearr->data) = 10;
    *(insertablearr->data + 1) = 11;

    dbytearray_insert(testarr, insertablearr, 1);

    printf("ok");
    for (int i = 0; i < testarr->size; i++) printf("%i\t", *(testarr->data + i));

    s = socket_open(Stream, TCP);
    atexit(on_exit);

    socket_bind(s, "127.0.0.1", 80);
    socket_listen(s, 1);

    printf("HTTP server started at port 80.\n");

    while (true)
    {
        Socket c = socket_accept(s);

        printf("Accepted client.\n");

        Sleep(10);
        char method[METHOD_MAX_LENGTH + 1];
        socket_recv(c, method, METHOD_MAX_LENGTH + 1);
        method[METHOD_MAX_LENGTH] = (char)0;

        if (!strcmp(method, "GET"))
        {
            /*const char *responce_data = "HTTP/1.0 200 OK\r\n";
            const char *content_type = "Content-Type: text/html\r\nContent-Length: 2\r\n\r\nok";*/
            printf("Sending data...\n");
            socket_send(c, "HTTP/1.0 ", 9);
            //fopen()
        }
        else
        {
            printf("Method not allowed. Allow: GET.\n");
            const char *responce_data = "HTTP/1.0 405 Method Not Allowed\r\nContent-Length: 0\r\nAllow: GET\r\n";
        }

        printf("Waiting before closing connection...\n");
        Sleep(10);

        socket_close(c);
        printf("Connection closed.\n\n");
    }

    exit(0);
}