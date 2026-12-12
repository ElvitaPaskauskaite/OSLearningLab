#include <stdio.h>        // printf, perror
#include <stdlib.h>       // general helpers (we'll use exit() later)
#include <unistd.h>       // close
#include <sys/socket.h>   // socket, setsockopt, bind
#include <netinet/in.h>   // struct sockaddr_in, htons, htonl, INADDR_ANY
#include <arpa/inet.h>    // inet_ntop: turns an IP address into text
#include <string.h>       // strlen

int main(void) {
    printf("OSLearningLab server starting\n");

    // Ask the operating system for a socket.
    // AF_INET = use IPv4 addresses, SOCK_STREAM = use TCP (a reliable stream of bytes).
    // We get back a file descriptor: a small number that stands for this socket.
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");   // print the reason it failed
        return 1;
    }
    printf("Got socket file descriptor %d\n", server_fd);

    // Allow the server to reuse port 8080 straight away after we stop it.
    // Without this, the OS can block the port for about a minute after a restart.
    int yes = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

    // Fill in the address we want to listen on.
    struct sockaddr_in addr = {0};            // start with every field set to 0
    addr.sin_family = AF_INET;                // an IPv4 address
    addr.sin_addr.s_addr = htonl(INADDR_ANY); // accept connections on any of this computer's network connections
    addr.sin_port = htons(8080);              // port 8080, converted to network byte order

    // Attach the socket to that address and port.
    // From now on, connections to port 8080 on this computer are meant for this program.
    if (bind(server_fd, (struct sockaddr *)&addr, sizeof addr) < 0) {
        perror("bind");     // e.g. "Address already in use" if another program has port 8080
        return 1;
    }
    printf("Bound to port 8080\n");

        // Tell the OS we're ready to receive connections.
    // 10 = how many connections can wait in a queue before we accept them.
    if (listen(server_fd, 10) < 0) {
        perror("listen");
        return 1;
    }
    printf("Listening on http://localhost:8080\n");

        // The server's main loop: serve one client, then go back and wait for the next.
    // It runs forever, so stop the server with Ctrl+C.
    while (1) {
        // Wait here until someone connects.
        // accept() gives us a NEW file descriptor just for talking to that one client.
        // server_fd stays as the "front door" that keeps listening for others.
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof client_addr;
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;       // something went wrong with this client: skip it and wait for the next
        }

        // Turn the client's IP address into readable text, e.g. "127.0.0.1".
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof client_ip);
        printf("Accepted a connection from %s (file descriptor %d)\n", client_ip, client_fd);

        // Send a short message to the client through its file descriptor.
        const char *message = "Hello from the OSLearningLab server!\n";
        send(client_fd, message, strlen(message), 0);

        close(client_fd);   // hang up on this client
    }

    close(server_fd);       // give the socket back to the operating system
    return 0;
}