CC = cc
CFLAGS = -Wall -Wextra -Werror -I. 
DEBUG_FLAGS = -g

NAME = minishell

SRC = minishell.c  utils.c Tokenize/ft_tokenize.c parser/parsing.c executer/ft_reader.c quote_chk.c  builtins/ft_echo.c  \
	Dolar_expand/dollar_expand.c Dolar_expand/dollar_utils.c  builtins/ft_pwd.c builtins/ft_cd.c  builtins/ft_exit.c redirection.c builtins/ft_env.c \
	builtins/ft_export.c builtins/builtin_utils.c builtins/ft_unset.c Tokenize/token_utils.c syntax_chk.c executer/executer.c free/frees.c builtins/builtin_utils2.c \
	Tokenize/token_utils2.c executer/exec_utils.c free/free2.c heredoc/heredoc_utils.c heredoc/heredoc.c heredoc/get_delims.c parser/parse_utils.c executer/exec_command.c \
	free/free_signal.c
OBJ = $(SRC:.c=.o)

LIBFT_DIR = ./libft
LIBFT = $(LIBFT_DIR)/libft.a

RL_LIB = -lreadline

all: $(NAME) 

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(OBJ) $(LIBFT) $(RL_LIB) -o $(NAME) 

$(LIBFT):
	make -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re