# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/21 11:47:28 by reriebsc          #+#    #+#              #
#    Updated: 2025/05/25 14:13:06 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME := fractol
CC := cc
CFLAGS := -Wall -Werror -Wextra -g -fsanitize=address

LIBMLX := ./MLX42
HEADERS := -I ./include -I $(LIBMLX)/include
LIBS := $(LIBMLX)/build/libmlx42.a -ldl -lglfw -pthread -lm

SRC_PATH := src
OBJ_DIR := obj
LIBFT_PATH := ./libft_extend
LIBFT := $(LIBFT_PATH)/libft.a

SRCS = $(SRC_PATH)/fractol.c \
       $(SRC_PATH)/untils.c \
	   $(SRC_PATH)/calculations.c \
	   $(SRC_PATH)/print.c \
	   $(SRC_PATH)/settings.c \
	   $(SRC_PATH)/zoom_and_keys.c \
	   $(SRC_PATH)/color.c

OBJS = $(SRCS:$(SRC_PATH)/%.c=$(OBJ_DIR)/%.o)

all: libmlx $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $@ $(HEADERS)
	@echo "✅ Executable $@ created successfully!"

$(OBJ_DIR)/%.o: $(SRC_PATH)/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) $(HEADERS) -I$(LIBFT_PATH) -c $< -o $@

$(LIBFT):
	@$(MAKE) -C $(LIBFT_PATH)

libmlx:
	@cmake $(LIBMLX) -B $(LIBMLX)/build
	@make -C $(LIBMLX)/build -j4

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_PATH) clean
	@echo "🧹 Object files removed"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_PATH) fclean
	@echo "🧹 Executable removed"

re: fclean all

.PHONY: all clean fclean re libmlx
