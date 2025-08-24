#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int createSocket() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation feild");
        exit(EXIT_FAILURE);
    }
    return server_fd;
}

void bindToPort(int port, int server_fd, struct sockaddr_in *addr_in) {
    addr_in -> sin_family = AF_INET;
    addr_in -> sin_addr.s_addr = INADDR_ANY;
    addr_in -> sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*) addr_in, sizeof(*addr_in)) < 0) {
        perror("Bind feiled");
        exit(EXIT_FAILURE);
    }
}

void listenForClients(int server_fd) {
    if (listen(server_fd, 1) < 0) {
        perror("Listen feiled");
        exit(EXIT_FAILURE);
    }
}

int acceptConnection(int server_fd, int client_fd, struct sockaddr_in *addr_in) {
    socklen_t addrlen = sizeof(*addr_in);
    client_fd = accept(server_fd, (struct sockaddr*) addr_in, &addrlen);
    if (client_fd < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
    return client_fd;
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in addr;
    char buffer[1024] = {0};

    server_fd = createSocket();

    // 2. Bind to port 8080
    bindToPort(8080, server_fd, &addr);

    // 3. Listen for clients
    listenForClients(server_fd);

     printf("Server listening on port 8080...\n");

    // 4. Accept connection
    client_fd = acceptConnection(server_fd, client_fd, &addr);

    // 5. Read data from client
    read(client_fd, buffer, sizeof(buffer));
    printf("Client sent:\b%s\n", buffer);

    // 6. Reply something
    char *msg = "Hello from C server!\n";
    write(client_fd, msg, strlen(msg));

    // 7. Close
    close(client_fd);
    close(server_fd);

    return 0;

}