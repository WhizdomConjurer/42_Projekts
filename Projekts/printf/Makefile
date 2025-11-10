# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/24 08:36:17 by reriebsc          #+#    #+#              #
#    Updated: 2025/03/24 08:45:46 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

GREEN = \033[32m
RED = \033[31m
RESET = \033[0m

# Name
NAME := libftprintf.a

CC := cc
CFLAGS := -Wall -Werror -Wextra -g #-fsanitize=address,undefined #-I$(LIBFT_PATH)


# Quell- und Objektdateien
SRCS = ft_printf.c \
             ft_putchar.c \
             ft_putstr.c \
             ft_putptr.c \
             ft_putnbr.c \
             ft_puthexa.c \

OBJS = $(SRCS:.c=.o)

all: $(NAME)

# $(NAME): $(OBJS)
# 	$(MAKE) -C $(LIBFT_PATH)
# 	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT)
# 	@echo "$(GREEN)✅ Executable $(NAME) created successfully!$(RESET)"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

${NAME}: ${OBJS}
	ar -rcs ${NAME} ${OBJS}

clean:
	$(RM) $(OBJS)
	@echo "\n🚮 $(RED) Binary files removed $(RESET) 🧹\n"

fclean: clean
	$(RM) $(NAME)
	@echo "\n🚮 $(RED) Executable files removed $(RESET) 🧹\n"

re: fclean all

.PHONY: all clean fclean re