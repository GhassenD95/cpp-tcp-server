# tcp-server

A tiny TCP chat server and client I built in C++ to understand how networking
actually works. No frameworks, just Linux sockets, threads and CMake.

Clients connect, type messages, and the server broadcasts them to everyone else
connected (you don't see your own).

## Build & run

```bash
cmake -S . -B build
cmake --build build
```

```bash
# terminal 1
./build/server

# terminal 2 (as many as you want)
./build/client
```

## Structure

- `src/main.cpp` — starts the server
- `src/Server.cpp` — `socket` → `bind` → `listen` → `accept`
- `src/Connection.cpp` — handles one connected client: `recv` → broadcast → `close`
- `client/main.cpp` — the client program (separate executable)

## How it works

The server accepts clients in a loop and spawns a thread per connection. The
threads share a list of connected file descriptors, protected by a mutex —
without it, two threads touching the list at once would silently corrupt it.

## What I learned

- The full TCP lifecycle: `socket` → `bind` → `listen` → `accept` → `recv`/`send` → `close`
- File descriptors are just numbers; a listening socket and a connected socket are not the same
- `recv()` gives raw bytes, not a string — no null terminator, you handle that
- Threads, data races, mutexes, RAII locking
- `connect()` on the client is the mirror of `bind`/`listen` on the server

## Limitations / next steps

- No usernames — messages have no sender info
- No framing. TCP is a byte stream, so one `recv()` can return half a message
  or two at once. Fine for tiny local messages, breaks under real load
- Loopback only, no graceful shutdown
- Next: a simple protocol (`NAME` command, newline framing), then an `epoll()`
  event loop instead of thread-per-connection
