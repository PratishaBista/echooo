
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

    // 2. Bind the socket to all available local IPv4 interfaces
    //    and the specified port.
    //    Associate the socket with a local network endpoint.
    sockaddr_in hint{};

    hint.sin_family = AF_INET;

    // TCP port numbers are 16-bit unsigned integers (0 to 65535).
    // htons() converts the port number from host byte order
    // to network byte order. https://www.iana.org/assignments/service-names-port-numbers
    hint.sin_port = htons(54000);

    // Convert the human-readable IPv4 address into binary network format.
    // 0.0.0.0 represents all available local IPv4 interfaces.
    inet_pton(AF_INET, "0.0.0.0", &hint.sin_addr);

    if (bind(listening, (sockaddr *)&hint, sizeof(hint)) == -1)
    {
        cerr << "Can't bind to IP/port!";
        close(listening);
        return -2;
    }

    // 3. Put the socket into listening mode.
    //    Allow the operating system to queue incoming connection requests.
    if (listen(listening, SOMAXCONN) == -1)
    {
        cerr << "Can't listen!";
        close(listening);
        return -3;
    }

    // 4. Accept an incoming client connection.
    //    Obtain a new connected socket for communication with that client.
    sockaddr_in client{};
    socklen_t clientSize = sizeof(client);

    int clientSocket = accept(listening,
                              (sockaddr *)&client,
                              &clientSize);

    if (clientSocket == -1)
    {
        cerr << "Problem with client connecting";
        close(listening);
        return -4;
    }

    // Close the listening socket because this server handles
    // only one client connection in its current implementation.
    close(listening);

    // 5. Retrieve and display the connected client's address information.
    char host[NI_MAXHOST];
    char svc[NI_MAXSERV];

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
        cout << host << " connected on "
             << ntohs(client.sin_port) << endl;
    }

    // 6. Receive data from the connected client and echo it back.
    //    Continue receiving and responding until the client disconnects
    //    or a communication error occurs.
    char buf[4096];

    while (true)
    {
        int byteRecv = recv(clientSocket, buf, sizeof(buf), 0);

        if (byteRecv == -1)
        {
            cerr << "There was a connection issue" << endl;
            break;
        }

        if (byteRecv == 0)
        {
            cout << "The client disconnected" << endl;
            break;
        }

        // Display the received bytes.
        cout << "Received: " << string(buf, byteRecv) << endl;

        // Send the received bytes back to the client.
        send(clientSocket, buf, byteRecv, 0);
    }

    // 7. Close the connected client socket.
    //    Release the socket resource after communication ends.
    close(clientSocket);

    return 0;
}