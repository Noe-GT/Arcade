##
## EPITECH PROJECT, 2025
## Arcade
## File description:
## Makefile
##

GLOBAL_DIR	=	src/global

CORE_DIR	=	src/core

GAMES_DIRS	=	src/games
GAMES	=	$(GAMES_DIRS)/menu	\
			$(GAMES_DIRS)/snake	\
			$(GAMES_DIRS)/minesweeper	\

GRAPHICAL_DIRS	=	src/graphicals
GRAPHICALS	=	$(GRAPHICAL_DIRS)/SFML	\
				$(GRAPHICAL_DIRS)/nCurses	\
				$(GRAPHICAL_DIRS)/SDL2	\

LIB_DIR	=	lib
EXEC	=	arcade

all:	global core games graphicals

global:
	make -C $(GLOBAL_DIR)

core:
	make global
	make -C $(CORE_DIR)

games:
	make global
	make -C $(GAMES_DIRS)
	$(foreach file, $(GAMES), make -C $(file);)

graphicals:
	make global
	make -C $(GRAPHICAL_DIRS)
	$(foreach file, $(GRAPHICALS), make -C $(file);)

clean:
	rm -rf $(LIB_DIR)
	make clean -C $(GLOBAL_DIR)
	make clean -C $(CORE_DIR)
	make clean -C $(GAMES_DIRS)
	make clean -C $(GRAPHICAL_DIRS)
	$(foreach file, $(GAMES), make clean -C $(file);)
	$(foreach file, $(GRAPHICALS), make clean -C $(file);)

fclean:	clean
	rm -f $(EXEC)

re:	fclean all

.PHONY:	all core games graphicals clean fclean re
