# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/29 16:34:22 by reriebsc          #+#    #+#              #
#    Updated: 2025/08/08 14:30:26 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Executable-Name
NAME := philo

# Compiler
CC := cc
CFLAGS := -Wall -Werror -Wextra #-g -fsanitize=thread -g

SRCS = utils.c \
		philo.c \
		philo_rotation.c \
		msg_err.c \
		monitoring.c \
		death_verify.c \
		eat.c \
		main.c \
		utils_2.c

# Objekt-Dateien
OBJS = $(SRCS:.c=.o)

# Targets
all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "$(GREEN)✅ Executable $@ created successfully!$(RESET)"

# Objektdateien-Regel
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Aufräumen der Objektdateien
clean:
	$(RM) $(OBJS)
	@echo "$(RED)🧹 Object files removed$(RESET)"

# Vollständig aufräumen inkl. Executable
fclean: clean
	$(RM) $(NAME)
	@echo "$(RED)🧹 Executable removed$(RESET)"

# Neuaufbau
re: fclean all

.PHONY: all clean fclean re