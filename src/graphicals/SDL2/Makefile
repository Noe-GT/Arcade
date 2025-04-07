##
## EPITECH PROJECT, 2025
## Arcade
## File description:
## Makefile
##

ROOT	=	../../..

CXX	=	g++
CXXFLAGS	=	-std=c++20 -Wall -Wextra -Werror -fno-gnu-unique -g3
CPPFLAGS	=	-I$(ROOT)/include

BIN_DIR	=	bin
LIB_DIR	=	$(ROOT)/lib

SRCS	=	SDL2.cpp	\

OBJS	=	$(SRCS:%.cpp=$(BIN_DIR)/%.o)

GLOBAL_OBJS	=	../../global/bin/*.o	\
				../bin/*.o	\

LIB	=	$(LIB_DIR)/arcade_sdl2.so

all:	$(LIB)

$(LIB):	$(OBJS)
	@mkdir -p $(LIB_DIR)
	$(CXX) -shared -o $(LIB) $(OBJS) $(GLOBAL_OBJS) -lSDL2 -lSDL2_image -lSDL2_ttf

$(BIN_DIR)/%.o:	%.cpp
	@mkdir -p $(BIN_DIR)
	$(CXX) -fPIC -c $< -o $@ $(CXXFLAGS) $(CPPFLAGS) -lSDL2 -lSDL2_image -lSDL2_ttf

clean:
	rm -rf $(BIN_DIR)

fclean:	clean

re:	fclean all

.PHONY:	all clean fclean re
