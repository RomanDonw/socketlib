#include "socket.h"

#include <windows.h>
#include <stdlib.h>

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    switch (fdwReason)
    {
        case DLL_PROCESS_ATTACH:
            WSADATA wsaData;
            WSAStartup(MAKEWORD(2, 2), &wsaData);    

            break;
        case DLL_PROCESS_DETACH:
            WSACleanup();
            
            break;
    }
    return TRUE;
}

inline __declspec(dllexport) Socket __cdecl socket_open(SocketType type, SocketProtocol protocol)
{
    return socket(AF_INET, type, protocol);
}

inline __declspec(dllexport) int __cdecl socket_close(Socket socket)
{
    return closesocket(socket);
}

__declspec(dllexport) int __cdecl socket_connect(Socket socket, const char *ip, unsigned short port)
{
    struct sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip);
    addr.sin_port = htons(port);

    return connect(socket, (SOCKADDR *)&addr, sizeof(addr));
}

__declspec(dllexport) int __cdecl socket_bind(Socket socket, const char *ip, unsigned short port)
{
    struct sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip);
    addr.sin_port = htons(port);

    return bind(socket, (SOCKADDR *)&addr, sizeof(addr));
}

inline __declspec(dllexport) int __cdecl socket_recv(Socket socket, char *out_buffer, int length)
{
    return recv(socket, out_buffer, length, 0);
}

inline __declspec(dllexport) int __cdecl socket_send(Socket socket, const char *in_buffer, int length)
{
    return send(socket, in_buffer, length, 0);
}

inline __declspec(dllexport) Socket __cdecl socket_accept(Socket socket)
{
    return accept(socket, NULL, NULL);
}

inline __declspec(dllexport) int __cdecl socket_listen(Socket socket, int backlog)
{
    return listen(socket, backlog);
}

inline __declspec(dllexport) int __cdecl socket_shutdown(Socket socket, SocketShutdownType type)
{
    return shutdown(socket, type);
}