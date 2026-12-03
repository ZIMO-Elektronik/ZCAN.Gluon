# ZCAN.Gluon
Portable C99 library for the ZIMO ZCAN protocol. Hardware-, driver- and OS-independent.

## Build and test (host)

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset test
```

## Documentation

Needs [Doxygen](https://www.doxygen.nl) in `PATH` and a Python venv with the Sphinx toolchain:

```sh
py -m venv .venv
.venv/Scripts/pip install -r docs/requirements.txt   # Linux: .venv/bin/pip
cmake --preset debug
cmake --build --preset debug --target ZCAN_GluonDocs  # -> build/docs/html/index.html
```
