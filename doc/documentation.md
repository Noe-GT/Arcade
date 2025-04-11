# Technical documentation

---

## Architecture:

![architecture UML](assets/architecture.png)

## Add a new game or a graphic library

---

To add a new game or a new graphic library to this arcade, you must follow these rules:

- You have to create a folder with the name of the game or the graphical library and place it in the good folder (```./src/games/[FOLDER]``` ```./include/games/[FOLDER]``` for games and ```./src/graphicals/[FOLDER]``` ```./include/graphicals/[FOLDER]```).
- Your game must inherit from [```./include/games/IGame.hpp```](../include/games/IGame.hpp) and implements methods. It is the same for graphic library ([```./include/graphicals/IGraphical.hpp```](../include/graphicals/IGraphical.hpp)).
- Create an [extern C function](assets/externc.png) in your class. This function will be executed when your shared object will be load in the program. Your function must be called ```getLibEntryPoint``` and return a C pointer to a ```IGame``` or ```IGraphical``` object.

Example:
```cpp
extern "C"
{
    your_lib *getLibEntryPoint(void)
    {
        return new your_lib;
    }
}
```
- Create your Makefile in your folder to compile your game or graphical library in shared object. Your shared object must be called in that way: ```arcade_[NAME_LIB_OR_GAME].so``` and it will be located in ```./lib/``` folder.
- Edit the ```Makefile``` at the root to execute your Makefile.
- Compile and run it.

## Game to Core commands
- commands must always be added at the end of the arcade::Data._texts vector
- commands always begin with "$-"
- commands can be added in chain
- a colon must be used to separate the command from the value "$-cmd:value"

# Available commands:
- swgme / swgrc
- swply
- score

# Lib switch ($-swgme / $-swgrc)
Graphical or game library switching.
Commands : "$-swgrc" for graphical or "$-swgme" for game.
Following the Commands must be colons and the lib name or the keyword $next.

Here are some examples:
- "$-swgme:$next"
- "$-swgme:$arcade_snake.so"
- "$-swgrc:$next"
- "$-swgrc:$arcade_sfml.so"

$next switches to the next available lib, ignoring the menu.

# Player name change ($-swply)
Change stored player name.
Following the Command must be colons and the player name.

Here are some examples:
- "$-swply:duckling"
- "$-swply:iamtheplayer"

# New score ($-score)
Add new score to the leaderboard if it is a high score.
Following the Command must be colons and the score as a number.

Here are some examples:
- "$-score:54"
- "$-score:147526"
- "$-score:0"

## Menu
Library names are passed to menu from core through the arcade::Data._texts vector of the menu under the following format:
["game1.so", "game2.so", ":", "graphical1.so", "graphical2.so", "$-libs"]
the vector is emptied by the menu after recuperating the libraries.