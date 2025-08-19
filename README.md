# tcp_packet_generator_sdk

A lightweight CLI-based SDK-style tool in C that builds and sends raw TCP SYN packets using Linux raw sockets.
The project mimics low-level ASIC SDK behavior by exposing APIs such as `initSocket`, `buildAndSendPacket`, and `closeSocket`.

---

## Features

- Raw TCP packet generation
- SDK-style function API
- SYN packets with custom IP and port
- Works on Linux systems with root permissions
- Separated into `tcp_packet.c / .h` and a main CLI file

---

## Build

```bash
gcc -o tcp_gen main.c tcp_packet.c
```
