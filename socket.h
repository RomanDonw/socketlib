#pragma once

#include <winsock2.h>
//#include <winsock.h>

typedef SOCKET Socket;

enum
{
    Stream = SOCK_STREAM,
    Datagram = SOCK_DGRAM
} typedef SocketType;

enum
{
    TCP = IPPROTO_TCP,
    UDP = IPPROTO_UDP,
    ICMP = IPPROTO_ICMP,
    IGMP = IPPROTO_IGMP
} typedef SocketProtocol;

/*enum
{
    Ok = 0,
    NetworkDown = WSAENETDOWN,
    InvalidSocket = WSAENOTSOCK,
    InvalidHandle = WSA_INVALID_HANDLE,
    NotEnoughMemory = WSA_NOT_ENOUGH_MEMORY,
    InvalidParameter = WSA_INVALID_PARAMETER,
    OperationAborted = WSA_OPERATION_ABORTED,
    IOIncomplete = WSA_IO_INCOMPLETE,
    IOPending = WSA_IO_PENDING,
    Interrupted = WSAEINTR,
    AccessDenied = WSAEACCES,
    Fault = WSAEFAULT,
    InvalidArgument = WSAEINVAL,
} typedef SocketError;*/

enum
{
    Receive = SD_RECEIVE,
    Send = SD_SEND,
    Both = SD_BOTH
} typedef SocketShutdownType;

__declspec(dllimport) Socket __cdecl socket_open(SocketType type, SocketProtocol protocol);
__declspec(dllimport) int __cdecl socket_close(Socket socket);
__declspec(dllimport) int __cdecl socket_connect(Socket socket, const char *ip, unsigned short port);
__declspec(dllimport) int __cdecl socket_bind(Socket socket, const char *ip, unsigned short port);
__declspec(dllimport) int __cdecl socket_recv(Socket socket, char *out_buffer, int length);
__declspec(dllimport) int __cdecl socket_send(Socket socket, const char *in_buffer, int length);
__declspec(dllimport) Socket __cdecl socket_accept(Socket socket);
__declspec(dllimport) int __cdecl socket_listen(Socket socket, int backlog);
__declspec(dllimport) int __cdecl socket_shutdown(Socket socket, SocketShutdownType type);