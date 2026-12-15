# PONG C CLONE

Implementation of pong in C, based on the pseudocode. It uses SDL2.

### PSEUDOCODE link

https://github.com/MoonSolo/pong-pseudocode

### BUILD AND PLAY

Needs `gcc`, `make`, `pkg-config` and SDL2 development files. On WSL2
(Ubuntu/Debian):

```
sudo apt install gcc make pkg-config libsdl2-dev
make
make run
```

Controls:

- Left paddle (player): Up / Down arrows
- Right paddle: bot (hard)
- Space or P: pause
- Escape or close button: quit
