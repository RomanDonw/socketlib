#include "socket.h"
#include <stdlib.h>
#include <stdio.h>

int main(void)
{
    Socket s = socket_open(Stream, TCP);

    socket_connect(s, "127.0.0.1", 80);

    const char *get_request = "GET / HTTP/1.0\r\nHost: localhost\r\n\r\n";
    socket_send(s, get_request, strlen(get_request));

    Sleep(10);

    char read_buff[1024];

    int read_bytes = socket_recv(s, read_buff, 1024);

    while (read_bytes > 0)
    {
        for (int i = 0; i < read_bytes; i++)
        {
            putchar(read_buff[i]);
        }

        read_bytes = socket_recv(s, read_buff, 1024);
    }

    socket_close(s);

    return 0;
}