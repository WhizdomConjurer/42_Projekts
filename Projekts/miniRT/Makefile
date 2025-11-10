# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ghodges <ghodges@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/03 14:52:48 by reriebsc          #+#    #+#              #
#    Updated: 2025/10/08 19:36:52 by ghodges          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME := miniRT
CC := gcc
CFLAGS := -Wall -Werror -Wextra -O3 -ffast-math -mavx2 -mfma

LIBMLX := ./MLX42
HEADERS := -I ./include -I $(LIBMLX)/include
LIBS := $(LIBMLX)/build/libmlx42.a -ldl -lglfw -lm -flto

SRC_PATH := src
OBJ_DIR := obj
LIBFT_PATH := ./libft_extend
LIBFT := $(LIBFT_PATH)/libft.a

SRCS = main.c \
		math/float_m3.c \
		math/float_v2_noise.c \
		math/float_v2_1.c \
		math/float_v2_2.c \
		math/float_v3_1.c \
		math/float_v3_2.c \
		math/float_v3_noise.c \
		math/float_v4.c \
		parsing/expand_cylinder.c \
		parsing/file_read.c \
		parsing/basic_parsing.c \
		parsing/color_parse.c \
		parsing/error.c \
		parsing/extra_features_parse.c \
		parsing/light.c \
		parsing/main_parsing.c \
		parsing/nm_parsing.c \
		parsing/nm_parsing_v2.c \
		parsing/obj_utils.c \
		parsing/parse_shape.c \
		parsing/parse_shape_v2.c \
		parsing/texture_parse.c \
		parsing/texture_parse_V2.c \
		parsing/torus_parse.c \
		parsing/utils_V1.c \
		parsing/utils_V2.c \
		parsing/utils_V3.c \
		grouping/grouping.c \
		grouping/light_groups.c \
		grouping/view_groups.c \
		render/occlusion_culling/cull_object_by_object.c \
		render/occlusion_culling/occlusion_culling.c \
		render/color_functions.c \
		render/color_functions_2.c \
		render/debug_text.c \
		render/intersections_plane.c \
		render/intersection_paraboloide.c\
		render/intersections.c \
		render/intersect_torus.c \
		render/normal_offset_functions.c \
		render/objects.c \
		render/objects_utils.c \
		render/utils.c \
		render/render_text.c \
		render/render.c \
		render/root.c \
		render/root_utils.c \
		render/sample.c \
		render/shade.c \
		render/sky_color_functions.c \
		render/texture_position.c \
		render/trace.c \
		user_interface/hooks.c \
		user_interface/hooks_V2.c \
		user_interface/window.c \
		user_interface/mouse_events.c \
		utils/numb_utils.c \
		utils/free_stuff.c 

THREAD_CONTEXT_SRC = render/thread_context.c

OBJS = $(SRCS:$(SRC_PATH)/%.c=$(OBJ_DIR)/%.o)
THREAD_CONTEXT_OBJ = $(THREAD_CONTEXT_SRC:$(SRC_PATH)/%.c=$(OBJ_DIR)/%.o)

all: libmlx $(NAME)

$(NAME): $(OBJS) $(THREAD_CONTEXT_OBJ) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJS) $(THREAD_CONTEXT_OBJ) $(LIBFT) $(LIBS) -o $@ $(HEADERS)
	@echo "✅ Executable $@ created successfully!"

$(OBJ_DIR)/%.o: $(SRC_PATH)/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) $(HEADERS) -I$(LIBFT_PATH) -c $< -o $@

$(LIBFT):
	@$(MAKE) -C $(LIBFT_PATH)

libmlx:
	@cmake $(LIBMLX) -B $(LIBMLX)/build
	@export CFLAGS="$(CFLAGS)"
	@make -C $(LIBMLX)/build -j4

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_PATH) clean
	@echo "🧹 Object files removed"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_PATH) fclean
	@echo "🧹 Executable removed"

re:
	make fclean
	make all

.PHONY: all clean fclean re libmlx
