# ZCAN.Gluon
Portable C99 library for the ZIMO ZCAN protocol. Hardware-, driver- and OS-independent.

Documentation: https://zimo-elektronik.github.io/ZCAN.Gluon/

Protocol spec: [Zimo CAN Protokoll 4.42](<docs/Zimo CAN Protokoll 4.42.pdf>)

## Build and test (host)

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset test
```
