# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/06 15:50:15 by reriebsc          #+#    #+#              #
#    Updated: 2025/09/06 16:31:54 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME     := harlFilter
CXX      := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++98 -pedantic

SRCS := main.cpp\
		Harl.cpp\
		
				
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