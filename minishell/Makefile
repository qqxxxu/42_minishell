# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/19 16:13:21 by quewonchin        #+#    #+#              #
#    Updated: 2026/10/05 15:04:05 by qchin            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= minishell
CC		= cc
LIBFT	= lib/libft
SRCDIR	= src
CFLAGS	= -Wall -Werror -Wextra -I. -I$(SRCDIR)
CFILES	= $(addprefix $(SRCDIR)/, \
		  minishell.c signals.c \
		  parse/tokenize.c parse/parse_tokens.c parse/expand_str.c \
		  parse/read_job.c parse/expand_str_utils.c \
		  execute/run_job.c execute/run_command.c \
		  execute/apply_redirections.c execute/heredoc.c \
		  execute/execve_status.c \
		  execute/path_search.c execute/build_argv.c \
		  execute/builtins/builtin_utils.c \
		  execute/builtins/builtin_echo.c execute/builtins/builtin_pwd.c \
		  execute/builtins/builtin_env.c execute/builtins/builtin_exit.c \
		  execute/builtins/builtin_unset.c \
		  execute/builtins/builtin_cd.c execute/builtins/builtin_cd_utils.c \
		  execute/builtins/builtin_export.c execute/builtins/builtin_export_utils.c \
		  execute/builtins/builtin_export_print.c \
		  utils/char.c utils/string.c utils/env.c utils/env2.c \
		  utils/token.c utils/job.c \
		  utils/command.c utils/redirection.c utils/debug.c \
		  utils/shell.c)
OFILES  = $(CFILES:.c=.o)

.PHONY:	all clean fclean re

all: $(NAME)

$(OFILES): src/minishell.h

$(NAME): $(OFILES) $(LIBFT)/libft.a
	make -C $(LIBFT)
	$(CC) $(CFLAGS) -o $(NAME) $(OFILES) -L$(LIBFT) -lft -lreadline

$(LIBFT)/libft.a:
	make -C $(LIBFT)

clean:
	rm -f $(OFILES)
	make clean -C $(LIBFT)

fclean: clean
	rm -f ./$(NAME)
	make fclean -C $(LIBFT)

re: fclean all
