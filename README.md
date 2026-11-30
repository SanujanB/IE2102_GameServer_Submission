# TCP-Based Multiplayer Game and Chat Server

**Student Name:** Sanujan Baskaran  
**Student ID:** IT24103796  
**Module:** IE2102 – Network Programming  
**Project Type:** Individual Academic Project

## Project Overview

This project implements two TCP-based server applications using the C programming language:

1. **Multiplayer Maths Game Server** – A TCP-based multiplayer game that allows multiple clients to connect and participate.
2. **Multithreaded Chat Server** – A TCP chat application that supports communication between multiple connected clients.

The project demonstrates practical concepts in network programming, socket communication, concurrency, and client-server architecture.

## Key Features

- TCP socket-based client-server communication.
- Multiplayer maths game functionality.
- Multithreaded chat server.
- Support for multiple simultaneous client connections.
- POSIX thread-based concurrency.
- Server-side logging and connection handling.

## Technologies Used

| Technology | Purpose |
|---|---|
| C | Core programming language |
| TCP/IP | Network communication |
| POSIX Threads | Multithreading |
| Linux / Kali Linux | Development and testing environment |
| Socket Programming | Client-server communication |

## Project Structure

- `game_server.c` – Multiplayer game server.
- `chat_server.c` – Multithreaded chat server.
- `client.c` – Client application.
- `chat_test.c` – Chat testing program.

## Testing

The chat server was tested with three simultaneous client connections to examine concurrent client handling and communication.

## Learning Outcomes

- Understanding TCP socket programming.
- Implementing client-server architecture.
- Managing multiple clients using threads.
- Applying concurrency concepts in C.
- Developing practical network programming skills.

## Author

**Sanujan Baskaran**  
Cybersecurity Undergraduate – SLIIT

GitHub: https://github.com/SanujanB

---

*Developed as an individual academic project for IE2102 – Network Programming.*
