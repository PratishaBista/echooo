# echooo

A TCP echo server using the Linux POSIX socket API.

The server uses IPv4 and TCP. It binds to `0.0.0.0` on port `54000`, listens for an incoming connection, and accepts one client at a time.

Once a client connects, the server receives data from it and sends the same data back. It keeps doing this until the client disconnects or a communication error occurs.

## How to run

Compile:

```bash
g++ main.cpp -o echooo
```

Run the server:

```bash
./echooo
```

Connect using netcat from another terminal:

```bash
nc 127.0.0.1 54000
```

Type something and the server should send it back.

## Current limitations

- Handles only one client connection.
- Uses blocking sockets.
- No concurrent client handling.
- Basic error handling.
