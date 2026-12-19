# Race

A small racing game prototype written in C++26, using C++ modules.

## Build

The included Makefile uses GCC's `-std=c++26 -fmodules-ts` flags.

```sh
make
./build/race
```

## Play

On each turn, choose:

- `a` to accelerate
- `b` to brake
- `c` to coast

The player and CPU race to the end of the track; the first to finish wins.
