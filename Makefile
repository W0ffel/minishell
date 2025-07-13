# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/01 14:17:31 by jbaetsen          #+#    #+#              #
#    Updated: 2025/07/13 13:36:25 by rmhazres         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ===================== #
#    	 Colors	        #
# ===================== #
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
MAGENTA='\033[0;35m'
CYAN='\033[0;36m'
RESET='\033[0m'

# ===================== #
#     Configuration     #
# ===================== #
CC = cc
CFLAGS = -Wall -Wextra -Werror -Iincludes
LIBFT_FLAGS = -L./libraries -lft

UNAME := $(shell uname)

#ifeq ($(UNAME), Linux)
#    CFLAGS += -fsanitize=address
#endif
#
ifeq ($(UNAME), Darwin)  # macOS
   # Homebrew path for GNU readline on macOS
   CFLAGS  += -I/opt/homebrew/opt/readline/include
   LDFLAGS += -L/opt/homebrew/opt/readline/lib
endif

# ===================== #
#      Directories      #
# ===================== #
SRC_DIR = src
OBJ_DIR = obj
INCLUDE_DIR = includes

# ===================== #
#    	  Files	        #
# ===================== #
NAME = minishell
LIBFT = ./libraries/libft.a

# ===================== #
#        Sources        #
# ===================== #
SRC_MAIN = 		src/main.c \
				src/temp.c

SRC_SIGNALS =	src/signals/signals.c \
				src/signals/heredoc_signals.c

SRC_ENV =		src/env/env_list.c \
				src/env/env_utils.c

SRC_EXECUTOR =  src/executor/exec_controls.c \
				src/executor/redirection.c \
				src/executor/exec.c\
				src/executor/exec_utils.c \
				src/executor/pipe.c \
				src/executor/heredoc.c\
				src/executor/prep_heredoc.c

SRC_BUILTINS = 	src/builtins/pwd.c \
				src/builtins/cd.c \
				src/builtins/echo.c \
				src/builtins/env.c \
				src/builtins/export.c \
				src/builtins/unset.c \
				src/builtins/exit.c \
				src/builtins/run_builtin.c\

SRC_UTILS = 	src/utils/shell_init.c \
				src/utils/str_utils.c \
				src/utils/str_two_utils.c \
				src/utils/args_utils.c \
				src/utils/memory.c \
				src/utils/fds.c\
				src/utils/shell_exit.c \
				src/utils/error.c

SRC_LEXER = 	src/lexer/lexer_utils.c \
				src/lexer/lexer.c \
				src/lexer/state_handling.c \
				src/lexer/redir_state_utils.c \
				src/lexer/token_utils.c \
				src/lexer/env_state_utils.c \
				src/lexer/assign.c \
				src/lexer/validate.c \
				src/lexer/quotes_logic.c

SRC_PARSER = 	src/parser/parser.c \
				src/parser/parser_utils.c \
				src/parser/parser_redirs.c \
				src/parser/parser_redir_utils.c \
				src/parser/parser_init.c \
				src/parser/parse_quotes.c \
				src/parser/parse_heredoc.c

SRC = 	$(SRC_MAIN) $(SRC_SIGNALS) $(SRC_ENV) $(SRC_BUILTINS) \
		$(SRC_UTILS) $(SRC_LEXER) $(SRC_PARSER) $(SRC_EXECUTOR) \

OBJ = $(patsubst src/%.c, $(OBJ_DIR)/%.o, $(SRC))

# ===================== #
#        Rules	        #
# ===================== #
all: $(LIBFT) $(NAME)

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $(NAME) $(LIBFT_FLAGS) $(LDFLAGS) -lreadline
	@echo $(GREEN)"Compiled $(NAME)"$(RESET)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo $(CYAN)"Compiling $<"$(RESET)

$(LIBFT):
	@$(MAKE) -C ./libft
	@mkdir -p ./libraries
	@cp ./libft/libft.a ./libraries
	@echo $(YELLOW)"Moving libft.a to ./libraries"$(RESET)

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C ./libft clean
	@echo $(RED)"Cleaning object files for minishell"$(RESET)

fclean: clean
	@rm -f $(NAME)
	@rm -f $(LIBFT)
	@rm -f ./includes/mlx.h
	@$(MAKE) -C ./libft fclean
	@echo $(RED)"Full clean complete"$(RESET)

re: fclean all

.PHONY: all clean fclean re