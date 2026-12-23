# Vehicle registry in C

A menu-driven program that stores vehicles and their owners. Users can add, remove, sort and search records. The registry loads saved data when the program starts.

[Read the project report](Vehicle_Registry_Portfolio.pdf) for a worked search example, implementation details and test results.

## Try it

With GCC installed, open a terminal in this folder and build the program.

```sh
gcc -std=c11 -Wall -Wextra main.c file.c -o vehicle_registry
```

Run `./vehicle_registry` on Linux or `.\vehicle_registry.exe` in Windows PowerShell. A Makefile is also included.

Choose **6** to generate a sample record, **5** to display it and **0** to save and quit. Reopen the program and choose **5** to check that the record survived the restart.

## Code

- `main.c` and `main.h` contain the menu, registry operations and data structures.
- `file.c` and `file.h` handle reading and writing the local data file.

Use fictional records for demos. Keep the generated `vehicle.registry` file private.
