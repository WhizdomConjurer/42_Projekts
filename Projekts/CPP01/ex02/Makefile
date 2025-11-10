# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/24 10:20:50 by reriebsc          #+#    #+#              #
#    Updated: 2025/08/24 10:21:23 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME     := HI_THIS_IS_BRAIN
CXX      := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++98 -pedantic

SRCS := main.cpp\
			
			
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
