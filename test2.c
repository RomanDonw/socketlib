#include "socket.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

Socket s;

void on_exit()
{
    printf("HTTP server stopped.");
    socket_close(s);
}

int main(void)
{
    s = socket_open(Stream, TCP);
    atexit(on_exit);

    socket_bind(s, "127.0.0.1", 80);
    socket_listen(s, 1);

    printf("HTTP server started at port 80.\n");

    while (true)
    {
        Socket c = socket_accept(s);

        printf("Accepted client.\n");

        const char *responce_data = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\nContent-Length: 2\r\n\r\nok";
        printf("Sending data...\n");
        socket_send(c, responce_data, strlen(responce_data));

        printf("Waiting before closing connection...\n");
        Sleep(10);

        socket_close(c);
        printf("Connection closed.\n\n");
    }

    exit(0);
}