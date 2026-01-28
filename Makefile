NAME = ircserv
SRC = main.cpp Server.cpp Client.cpp auth.cpp
OBJ = $(SRC:%.cpp=%.o)
FLAGS = -Wall -Wextra -Werror -std=c++98 -pedantic
CC = c++
RM = rm -f

%.o: %.cpp
	$(CC) $(FLAGS) -c $^ -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) $^ -o $@

clean:
	$(RM) $(OBJ)

fclean: clean

re: fclean all

.PHONY: all clean fclean re
