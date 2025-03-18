##
## EPITECH PROJECT, 2025
## Arcade
## File description:
## Makefile
##

CXX	=	g++
CXXFLAGS	=	-std=c++20 -Wall -Wextra -Werror -fno-gnu-unique -g3
CPPFLAGS	=	-I./include

SRC_DIR	=	src/
CORE_SRCS	=	$(SRC_DIR)Main.cpp	\

BIN_DIR	=	bin/
CORE_OBJS	=	$(CORE_SRCS:$(SRC_DIR)%.cpp=$(BIN_DIR)%.o)

EXEC	=	arcade

all:	$(EXEC)

$(EXEC):	$(CORE_OBJS)
	$(CXX) -o $(EXEC) $(CORE_OBJS)

$(BIN_DIR)%.o:	$(SRC_DIR)%.cpp
	@mkdir -p $(BIN_DIR)
	$(CXX) -c $< -o $@ $(CXXFLAGS) $(CPPFLAGS)

clean:
	rm -rf $(BIN_DIR)

fclean:	clean
	rm -f $(EXEC)

re:	fclean all

.PHONY:	all clean fclean re
