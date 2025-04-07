##
## EPITECH PROJECT, 2025
## Arcade
## File description:
## Makefile
##

ROOT	=	../..

CXX	=	g++
CXXFLAGS	=	-std=c++20 -Wall -Wextra -Werror -fno-gnu-unique -g3
CPPFLAGS	=	-I$(ROOT)/include

BIN_DIR	=	bin

SRCS	=	Main.cpp	\
			Core.cpp	\
			LibLister.cpp	\
			ScoreManager.cpp	\

OBJS	=	$(SRCS:%.cpp=$(BIN_DIR)/%.o)

GLOBAL_OBJS	=	../global/bin/*.o

EXEC	=	arcade

all:	$(ROOT)/$(EXEC)

$(ROOT)/$(EXEC):	$(OBJS)
	$(CXX) -o $(EXEC) $(OBJS) $(GLOBAL_OBJS)
	@mv $(EXEC) $(ROOT)

$(BIN_DIR)/%.o:	%.cpp
	@mkdir -p $(BIN_DIR)
	$(CXX) -c $< -o $@ $(CXXFLAGS) $(CPPFLAGS)

clean:
	rm -rf $(BIN_DIR)

fclean:	clean

re:	fclean all

.PHONY:	all clean fclean re
