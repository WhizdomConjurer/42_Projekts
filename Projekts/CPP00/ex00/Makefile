# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/23 09:41:51 by reriebsc          #+#    #+#              #
#    Updated: 2025/08/23 13:49:19 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME     := megaphone
CXX      := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++98 -pedantic

SRCS := megaphone.cpp
OBJS := $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	@echo "🧹 Object files removed"

fclean: clean
	rm -f $(NAME)
	@echo "🧹 Executable removed"

re: fclean all

.PHONY: all clean fclean re

