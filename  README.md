This project has been created as part of the 42 curriculum by abdsebba, ahbilla, sidrissi

## Description
The **ft_irc** project involves developing an IRC (Internet Relay Chat) server in **C++98**.
The project focuses on handling multiple client connections simultaneously using non-blocking I/O and the `poll()` function.
The server allows users to authenticate, join channels, and exchange messages in real-time, following the standard IRC protocol requirements.

*****## Instructions ##*****

### Compilation
The project includes a `Makefile` to compile the source code. To build the executable, run:
```bash
make all
```
The resulting executable will be named `ircserv`.


### Execution
Run the server by specifying a port and a connection password:
```bash
./ircserv <port> <password>
```

**Requirements:**
* **Port:** Must be a numeric value within the range **1024–65535**.
* **Password:** Must meet the following security criteria:
    * Length: **4 to 10 characters**.
    * Content: Must contain **alphanumeric characters** (letters and numbers).
    * Special Character: Must include at least one of these symbols: **@** or **#**.


### Usage
You can test the server using an IRC client or **Netcat**:
```bash
nc localhost <port>
```
Commands like `PASS`, `NICK`, `USER`, `MODE`, `KICK`, `INVITE`, `TOPIC`, `JOIN`, and `PRIVMSG` are supported once connected and authenticated.


## Technical Implementation
The server relies on the following key system calls to manage network communication:

* **socket()**: Creates the endpoint for communication (the server socket).
* **setsockopt()**: Used to set options like `SO_REUSEADDR` so the port can be reused immediately after the server stops.
* **fcntl()**: Sets file descriptors to non-blocking mode, ensuring the server doesn't hang while waiting for data.
* **bind()**: Assigns the specified port number and IP address to the socket.
* **listen()**: Marks the socket as a passive socket that will be used to accept incoming connection requests.
* **accept()**: Extracts the first connection request from the queue and creates a new connected socket for the client.
* **poll()**: Monitors multiple file descriptors simultaneously, waiting for events (like data being ready to read) without busy-waiting.
* **recv() / send()**: Used to receive messages from and send messages to connected clients.
* **close()**: Properly terminates the connection and frees the file descriptor.


## Bonus Features

### Helper Bot
The server includes an integrated bot to assist users. To interact with it, send a private message to `!HelperBot`:
```bash
PRIVMSG !HelperBot :!HELP
```
The bot processes specific commands and provides automated responses to help users navigate the server.

### File Transfer (DCC SEND)
The server supports the **DCC (Direct Client-to-Client)** protocol for file transfers.
This allows a user to send files directly by notifying the recipient of the file details, IP address (in long format), and port.

**Example transfer flow:**
1. The sender notifies the recipient using the DCC SEND command.
2. The recipient listens on the specified port to receive the raw data.

```bash
{
  echo -e "PASS password@"
  echo -e "NICK filebot"
  echo -e "USER filebot 0 * :filebot"
  sleep 2
  echo -e "PRIVMSG ahmed :\001DCC SEND user.txt 2130706433 9999 395\001"
  sleep 5
} | nc localhost 8080
```
*Sender side:* `nc -l 9999 < user.txt`


## Resources
- **Modern IRC Specifications**: [https://modern.ircdocs.horse/] — Used for detailed documentation on user messages and command formatting.
- **IRC WebSocket & Client Tester**: [https://ircdocs.horse/tools/wstester] — Used for testing server responses and client-server interaction.
- **Man Pages**: Documentation for `socket`, `bind`, `listen`, and `accept`.


### AI Usage
AI was utilized during this project for the following specific tasks:
- **Function Clarification**: Explaining the behavior and parameters of specific system calls and standard library functions required for network programming.
- **Debugging Support**: Assisting in identifying logic errors, resolving memory leaks, and troubleshooting edge cases within the command parsing and event loops.