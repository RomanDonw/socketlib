#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "socket.h"
#include "dynamicbytearray.h"

#define RECV_BUFFER_SIZE 1024

Socket s;

DBYTEARRAY *METHOD_GET;

void on_exit()
{
    printf("HTTP server stopped.");
    socket_close(s);

    dbytearray_delete(METHOD_GET);
}

int main(void)
{
    METHOD_GET = dbytearray_fromstr("GET");
    dbytearray_printasstring(METHOD_GET);

    // ===================================================================

    DBYTEARRAY *testarr = dbytearray_new(10);
    for (int i = 0; i < 10; i++) *(testarr->data + i) = i;
    dbytearray_print(testarr);

    DBYTEARRAY *insertablearr = dbytearray_new(4);
    *(insertablearr->data) = 10;
    *(insertablearr->data + 1) = 11;
    *(insertablearr->data + 2) = 12;
    *(insertablearr->data + 3) = 13;
    dbytearray_print(insertablearr);

    dbytearray_insert(testarr, insertablearr, 1);
    dbytearray_print(testarr);
    
    dbytearray_remove(testarr, 7, 3);
    dbytearray_print(testarr);

    dbytearray_delete(insertablearr);
    dbytearray_delete(testarr);

    // ===================================================================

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

        // read all data from client

        socket_shutdown(c, Send);
        DBYTEARRAY *in_buffer = dbytearray_new(0);
        DBYTEARRAY *recv_buffer = dbytearray_new(RECV_BUFFER_SIZE);
        int received_bytes;
        do
        {
            received_bytes = socket_recv(c, recv_buffer->data, RECV_BUFFER_SIZE);
            printf("Received bytes: %i\n", received_bytes);
            dbytearray_printasstring(recv_buffer);
            dbytearray_pushback(in_buffer, recv_buffer);
            printf("ok");
        } while (received_bytes > 0);
        dbytearray_delete(recv_buffer);

        printf("\nReceived all data from client.\n");

        // parse request & send responce

        socket_shutdown(c, Both);
        
        size_t index;
        if (dbytearray_findfirst(&index, in_buffer, ' ', 0))
        {
            DBYTEARRAY *method = dbytearray_new(index);
            dbytearray_copy(method, in_buffer, 0, 0, index);

            printf("Method size: %i\t", method->size);
            dbytearray_printasstring(method);

            printf("METHOD GET size: %i\t", METHOD_GET->size);
            dbytearray_printasstring(METHOD_GET);

            if (dbytearray_compare(method, METHOD_GET))
            {
                const char *responce_data = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\nContent-Length: 2\r\n\r\nok";/*
                const char *content_type = "Content-Type: text/html\r\nContent-Length: 2\r\n\r\nok";*/
                printf("Sending data...\n");
                socket_send(c, responce_data, strlen(responce_data));
                //fopen()
            }
            else
            {
                printf("Method not allowed. Allow: GET\n");
                const char *responce_data = "HTTP/1.0 405 Method Not Allowed\r\nContent-Length: 0\r\nAllow: GET\r\n";
                socket_send(c, responce_data, strlen(responce_data));
            }
            dbytearray_delete(method);

            printf("Waiting before closing connection...\n");
            Sleep(10);
        }

        // clean-up & close connection

        dbytearray_delete(in_buffer);

        socket_close(c);
        printf("Connection closed.\n\n");
    }

    exit(0);
}