# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yzhang2 <yzhang2@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/14 14:52:10 by yzhang2           #+#    #+#              #
#    Updated: 2026/05/14 17:01:20 by yzhang2          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = base
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -Iincludes
RM = rm -rf
SRC_DIR = src
OBJ_DIR = objs
SRC = $(SRC_DIR)/main.cpp \
	$(SRC_DIR)/Base.cpp \
	$(SRC_DIR)/Identify.cpp
OBJ = $(SRC:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
