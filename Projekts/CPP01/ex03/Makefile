# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/24 11:31:20 by reriebsc          #+#    #+#              #
#    Updated: 2025/08/24 11:59:28 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME     := Unnecessary_violence
CXX      := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++98 -pedantic

SRCS := main.cpp\
			Weapon.cpp\
			HumanA.cpp\
			HumanB.cpp\
				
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
