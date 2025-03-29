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