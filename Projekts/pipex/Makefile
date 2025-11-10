# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/17 10:56:19 by reriebsc          #+#    #+#              #
#    Updated: 2025/04/29 12:43:19 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Executable-Name
NAME := pipex
NAME_BONUS := pipex_bonus

# Compiler
CC := cc
CFLAGS := -Wall -Werror -Wextra -g -fsanitize=address

# Pfade
SRC_PATH := src
SRC_BONUS_PATH := src_bonus
#OBJ_PATH := obj
LIBFT_PATH := libft_extend
LIBFT := $(LIBFT_PATH)/libft.a

# Quellen
SRCS = $(SRC_PATH)/pipex.c \
       $(SRC_PATH)/utils.c \
	   $(SRC_PATH)/helperfunktions.c \
	   $(SRC_PATH)/prozess.c \
	   $(SRC_PATH)/execute.c

SRCS_BONUS = $(SRC_BONUS_PATH)/pipex_bonus.c \
             $(SRC_BONUS_PATH)/utils_bonus.c \
			 $(SRC_BONUS_PATH)/bonus_execute.c \
			 $(SRC_BONUS_PATH)/helperfunktions_bonus.c

# Objekt-Dateien
OBJS = $(SRCS:.c=.o)
OBJS_BONUS = $(SRCS_BONUS:.c=.o)

# Targets
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "$(GREEN)✅ Executable $@ created successfully!$(RESET)"

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(OBJS_BONUS) $(LIBFT)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "$(GREEN)✨ Bonus executable $@ created successfully!$(RESET)"

# Objektdateien-Regel
%.o: %.c
	$(CC) $(CFLAGS) -I$(LIBFT_PATH) -c $< -o $@

#@mkdir -p $(OBJ_PATH)

# libft bauen
$(LIBFT):
	@$(MAKE) -C $(LIBFT_PATH)

clean:
	$(RM) $(OBJS) $(OBJS_BONUS)
	@$(MAKE) -C $(LIBFT_PATH) clean
	@echo "$(RED)🧹 Object files removed$(RESET)"

fclean: clean
	$(RM) $(NAME) $(NAME_BONUS)
	@$(MAKE) -C $(LIBFT_PATH) fclean
	@echo "$(RED)🧹 Executables removed$(RESET)"

re: fclean all

.PHONY: all clean fclean re bonus