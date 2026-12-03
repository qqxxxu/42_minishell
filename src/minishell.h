/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qchin <qchin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/02 17:21:47 by qixu              #+#    #+#             */
/*   Updated: 2026/10/05 16:31:46 by qchin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "lib/libft/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <unistd.h>
// clang-format off
# include <readline/history.h>
# include <readline/readline.h>
// clang-format on

# define REDIR_FLAGS 0644

typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_IN,
	T_OUT,
	T_APPEND,
	T_HEREDOC
}					t_token_type;

typedef struct s_token
{
	char			*data;
	int				type;
	struct s_token	*next;
}					t_token;

typedef struct s_redirection
{
	int						type;
	char					*pathname;
	char					*pathname_raw;
	int						heredoc_fd;
	struct s_redirection	*next;
}					t_redirection;

typedef struct s_command
{
	char			*pathname;
	t_token			*tokenlist;
	t_redirection	*redirection;
}					t_command;

typedef struct s_job
{
	t_command		*command;
	struct s_job	*job;
}					t_job;

typedef struct s_shell
{
	char	**envp;
	char	*history_entry;
	int		status;
	int		saved_in;
	int		saved_out;
	t_job	*job;
	pid_t	*pids;
}					t_shell;

extern int			g_signal;

t_token				*new_token(int size);
t_token				*copy_token(t_token *token);
t_token				*last_token(t_token *token);
void				free_token(t_token *token);
int					syntax_error_near_token(t_shell *shell, t_token *token);
t_redirection		*new_redirection(void);
t_redirection		*last_redir(t_redirection *redirection);
void				free_redirection(t_redirection *redirection);
t_command			*new_command(void);
void				free_command(t_command *command);
t_job				*new_job(void);
void				free_job(t_job *job);
void				init_shell(t_shell *shell, char **envp);
void				clean_exit(t_shell *shell, int status);
int					count_stages(t_job *job);
int					is_space(char c);
int					is_quote(char c);
int					is_operator(char c);
int					has_quotes(char *s);
int					is_blank(char *s);
int					has_slash(char *s);
void				strcat_char(char **dest, char c);
t_job				*read_job(t_shell *shell, char *prompt);
void				print_tokens(t_token *token);
void				print_job(int indent, t_job *job);
t_token				*tokenize(t_shell *shell, char *buffer);
t_job				*parse_tokens(t_shell *shell, t_token *token);
int					dollar_sign(t_shell *shell, char **result, char **s);
char				*expand_str(t_shell *shell, char *s, int no_vars,
						int no_state);
char				**copy_env(char **env);
int					read_heredocs(t_shell *shell, t_job *job);
void				close_heredocs(t_job *job);
int					apply_redirections(t_shell *shell, t_redirection *redir);
int					run_command(t_shell *shell, t_command *command);
char				*get_valid_path(t_shell *shell, t_command *cmd,
						char **argv);
int					execve_status(t_shell *shell, t_command *cmd,
						char *path, char **argv);
void				run_lone_builtin(t_shell *shell, t_job *job);
void				run_job(t_shell *shell, t_job *job);
char				*get_env_value(char **envp, char *var);
char				*find_command_path(char *cmd, char **envp);
int					is_builtin(char *str);
int					run_builtin(t_shell *shell, t_command *command);
char				**build_argv(t_shell *shell, t_command *command);
void				free_argv(char **argv);
int					builtin_pwd(t_shell *shell, char **argv);
int					builtin_echo(t_shell *shell, char **argv);
int					builtin_env(t_shell *shell, char **argv);
int					builtin_unset(t_shell *shell, char **argv);
int					builtin_export(t_shell *shell, char **argv);
int					builtin_cd(t_shell *shell, char **argv);
int					builtin_exit(t_shell *shell, char **argv);
int					is_valid_identifier(char *str);
int					is_valid_export_key(char *str);
int					get_key_len(char *str);
int					find_key_index(char **envp, char *str, int key_len);
int					env_len(char **envp);
int					print_export(char **envp);
char				**append_env(char **envp, char *new_env);
void				set_env_value(t_shell *shell, char *key, char *value);
void				setup_prompt_signals(void);
void				setup_parent_signals(void);
void				restore_child_signals(void);
void				free_array(char **arr);
void				free_shell(t_shell *shell);
void				minishell_perror(char *s);

#endif
