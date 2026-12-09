#include <iostream>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <string.h>
#include <string>

using namespace std;

int main()
{
    // 1. Create a TCP socket using the IPv4 address family.
    //    Obtain a file descriptor from the operating system.
    int listening = socket(AF_INET, SOCK_STREAM, 0);

    if (listening == -1)
    {
        cerr << "Can't create socket!";
        return -1;
    }

    // 2. Bind the socket to any available IP address( network card running on this local machine) and port.
    //    Associate the socket with a network endpoint.
    sockaddr_in hint{};

    hint.sin_family = AF_INET;

    // tcp port numbers are 16-bit unsigned integers (0 to 65535) https://www.webopedia.com/reference/well-known-tcp-port-numbers/
    hint.sin_port = htons(54000); // stands for host to network short , its going to flip those bits depending on whatever machine it is, there is also ntohs network to host short

    inet_pton(AF_INET, "0.0.0.0", &hint.sin_addr); // human-readable ip  to binary network

    if (bind(listening, (sockaddr *)&hint, sizeof(hint)) == -1)
    {
        cerr << "Can't bind to IP/port!";
        close(listening);
        return -2;
    }

    // 3. Put the socket into listening mode.
    //    Allow the operating system to queue incoming connections.
    if (listen(listening, SOMAXCONN) == -1) // DEPENDING ON OS
    {
        cerr << "cant listen";
        return -3;
    }

    // 4. Accept an incoming client connection.
    //    Obtain a new connected socket for client communication.
    sockaddr_in client;
    socklen_t clientSize = sizeof(client);
    char host[NI_MAXHOST];
    char svc[NI_MAXSERV];

    int clientSocket = accept(listening,
                              (sockaddr *)&client,
                              &clientSize);

    if (clientSocket == -1)
    {
        cerr << "Problem with client connecting";
        return -4;
    }

    close(listening);

    memset(host, 0, NI_MAXHOST);
    memset(svc, 0, NI_MAXSERV);

    int result = getnameinfo((sockaddr *)&client,
                             sizeof(client),
                             host,
                             NI_MAXHOST,
                             svc,
                             NI_MAXSERV,
                             0);
    if (result == 0)
    {
        cout << host << " connected on " << svc << endl;
    }
    else
    {
        inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
        cout << host << " connected on " << ntohs(client.sin_port) << endl;
    }

    // 5. Receive data from the connected client.
    //    Handle incoming bytes and process the received data.

    // 6. Echo the received data back to the client.
    //    Send the received bytes through the connected socket.

    // 7. Close the client socket.
    //    Release the connected socket resource.

    // 8. Close the listening socket.
    //    Release the server socket during shutdown.

    return 0;
}
