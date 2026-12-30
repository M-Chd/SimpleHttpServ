# SimpleHttpServ

A small HTTP server written in C with the WinSock API, built to understand what happens between a browser and a server when you open a page.

No HTTP library: the program opens the socket, reads the request, parses it, finds the requested file and builds the response itself. There is also a Python version in the repository.

Only the `GET` method is supported for now.

## How it works

```
Client                              Server
  |                                    |  socket / bind / listen (port 8080)
  |------------- connect ------------->|  accept
  |------ GET /home.html HTTP/1.1 ---->|  recv, parse the request
  |                                    |  read templates/home.html
  |<----- HTTP/1.1 200 OK + page ------|  send
  |                                    |  close
```

## Build and run (Windows)

You need GCC through MinGW-w64.

```sh
git clone https://github.com/M-Chd/SimpleHttpServ.git
cd SimpleHttpServ/Server_C
gcc -Wall -Wextra -g -Isrc main.c src/*.c -o server.exe -lws2_32
./server.exe
```

Then open <http://localhost:8080> in a browser.

Run the server from the `Server_C` folder, since pages are looked up in `./templates`.

The `-d` option prints the raw request in hexadecimal and ASCII:

```sh
./server.exe -d
```

## Project layout

```
Server_C/
├── main.c              runs the steps in order
├── src/
│   ├── server.c        sockets: setup, receive, send
│   ├── parserHttp.c    request parsing
│   └── file.c          reads files and builds the response
└── templates/          HTML pages being served

ServerPython/           the same idea in Python
```

## Current limitations (C server)

- It handles a single request, then exits.
- The method is not checked yet: a `POST` request gets the same response as a `GET`.
- Paths are not filtered (`..` can escape `templates/`). Do not expose it on a network.
- Every response is sent as `text/html`.

## License

MIT
