# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/17 10:56:19 by reriebsc          #+#    #+#              #
#    Updated: 2025/05/17 11:40:59 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Executable-Name
NAME := push_swap
NAME_BONUS := checker

# Compiler
CC := cc
CFLAGS := -Wall -Werror -Wextra -g -fsanitize=address

# Pfade
OPERATION_PATH := operations
SRC_PATH := src
#SRC_BONUS_PATH := src_bonus
#OBJ_PATH := obj
LIBFT_PATH := libft_extend
LIBFT := $(LIBFT_PATH)/libft.a

# Quellen
SRCS = $(OPERATION_PATH)/push.c \
       $(OPERATION_PATH)/reverse_rotate.c \
	   $(OPERATION_PATH)/rotate.c \
	   $(OPERATION_PATH)/swap.c \
	   $(SRC_PATH)/chunk_sort.c \
	   $(SRC_PATH)/parser.c \
	   $(SRC_PATH)/push_swap.c \
	   $(SRC_PATH)/stack_free_create.c \
	   $(SRC_PATH)/tiny_sort.c \
	   $(SRC_PATH)/utils.c

SRCS_BONUS = $(SRC_PATH)/bonus.c \
			 $(SRC_PATH)/stack_free_create.c \
			 $(OPERATION_PATH)/reverse_rotate.c \
			 $(OPERATION_PATH)/rotate.c \
			 $(OPERATION_PATH)/push.c \
			 $(OPERATION_PATH)/swap.c \
			 $(SRC_PATH)/parser.c \
			 $(SRC_PATH)/utils.c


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