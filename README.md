# Arcade

---

## Project

---

The purpose of this project is to create an Arcade that it contains at least 2 games with at least 3 graphical libraries.

### graphical libraries:

- SDL2
- SFML
- nCurses

### Games available:

- Snake
- MineSweeper

## Compilation

---

Linux:
```shell
$ make
```
> Will compile the entire project.

```shell
$ make core
```
> Will compile only the core of the program.

```shell
$ make graphicals
```
> Will only compile the graphical libraries.

```shell
$ make games
```
> Will only compile the games.

> **Note:** Shared Objects will be located in ```./lib/``` folder at the root of this project.

## Launching

---

Linux:
```shell
$ ./arcade ./lib/arcade_[GRAPHIC_LIBRARY].so
```

## Technical documentation

---

You can find the technical documentation [here](./doc/documentation.md).

## Credit

---

This project was realised by:

- [Killian Quintin](https://github.com/QUINTIN-Killian)
- [Noe Gebert](https://github.com/Noe-GT)
- [Lorenzo La Rocca](https://github.com/lorenzolarc)

And we share the architecture with:

- [nicolas.nunney@epitech.eu](https://github.com/nicolasnny)
- [max.robert@epitech.eu](https://github.com/MaxxRobert)