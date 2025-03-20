##
## EPITECH PROJECT, 2025
## Arcade
## File description:
## Makefile
##

CORE_DIR	=	src/core

GAMES_DIRS	=	src/games
GAMES	=	#$(GAMES_DIRS)/minesweeper	\
			#$(GAMES_DIRS)/snake

GRAPHICAL_DIRS	=	src/graphical
GRAPHICALS	=	#$(GRAPHICAL_DIRS)/nCurses	\
				#$(GRAPHICAL_DIRS)/SDL2	\
				#$(GRAPHICAL_DIRS)/SFML

LIB_DIR	=	lib
EXEC	=	arcade

all:	core games graphicals

core:
	make -C $(CORE_DIR)

games:
	$(foreach file, $(GAMES), make -C $(file);)

graphicals:
	$(foreach file, $(GRAPHICALS), make -C $(file);)

clean:
	rm -rf $(LIB_DIR)
	make clean -C $(CORE_DIR)
	$(foreach file, $(GAMES), make clean -C $(file);)
	$(foreach file, $(GRAPHICALS), make clean -C $(file);)

fclean:	clean
	rm -f $(EXEC)

re:	fclean all

.PHONY:	all core games graphicals clean fclean re
