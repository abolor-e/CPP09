NAME		= PmergeMe

CC			= c++

CFLAGS		= -Wall -Werror -Wextra -std=c++98 -g -fsanitize=address

SRCS		= main.cpp PmergeMe.cpp

OBJS		= $(SRCS:.cpp=.o)

all:		$(NAME)

%.o:		%.cpp
			$(CC) $(CFLAGS) -c $< -o $@

$(NAME):	$(OBJS)
			$(CC) $(CFLAGS) $^ -o $(NAME)

clean:
			rm -f $(OBJS)

fclean: 	clean
			rm -f $(NAME)

re:			fclean all

PHONY:		clean fclean all re