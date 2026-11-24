# **************************************************************************** #
#                                                                              #
#                                                         ::::::::             #
#    Makefile                                           :+:    :+:             #
#                                                      +:+                     #
#    By: akadirog <akadirog@student.codam.nl>         +#+                      #
#                                                    +#+                       #
#    Created: 2026/11/20 19:04:22 by akadirog      #+#    #+#                  #
#    Updated: 2026/11/24 15:22:04 by akadirog      ########   odam.nl          #
#                                                                              #
# **************************************************************************** #

#PROTOTYPE MAKEFILE FOR GNL. NOT NEEDED TO SUBMIT

CC = cc
CFLAGS = -Wall -Werror -Wextra
NAME = get_next_line
SOURCES = get_next_line.c get_next_line_utils.c
OBJECTS = $(SOURCES:.c=.o)

all: $(NAME)

$(NAME): $(OBJECTS) get_next_line.h
	ar rcs $(NAME) $(OBJECTS)

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

