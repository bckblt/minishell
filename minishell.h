/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 14:52:02 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 05:08:11 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "./libft/libft.h"
# include <sys/wait.h>
# include <signal.h>
# include <fcntl.h>
# include <sys/stat.h>

extern volatile sig_atomic_t	g_signal;

typedef struct s_list
{
	char	**paths;
	char	*input;
	char	*path;
	char	*home;
	char	**env;
	int		exit_code;
	int		command_c;
}	t_list;

typedef struct s_fd
{
	int	stdout;
	int	stderr;
	int	stdin;
	int	prev_pipe_in;
	int	pipe_fd[2];
	int	heredoc_fd;
}	t_fd;

typedef struct s_token
{
	char			*value;
	char			*type;
	char			*input;
	int				quote_num;
	int				spc;
	struct s_token	*next;
}	t_token;

typedef struct s_cmd
{
	char			**command;
	char			**redirections;
	int				quote_num;
	int				pipe_fd[2];
	struct s_cmd	*next;
	struct s_fd		*fd;
}	t_cmd;

typedef struct s_expand
{
	char	*tmp;
	char	*str;
}	t_expand;

typedef struct s_token_data
{
	int		i;
	char	*word;
	int		quote;
	int		len;
}	t_token_data;

typedef struct s_fd_data
{
	int	prev_pipe_in;
	int	pipe_fd[2];
	int	heredoc_fd;
}	t_fd_data;

typedef struct s_hdoc_ctx
{
	t_list		*mini;
	t_cmd		*cmd;
	const char	*del;
}	t_hdoc_ctx;

void		handler_for_child(int signum);
void		fd_closer_right(char *file, t_list *mini);
void		fd_closer(char *file, t_list *mini);
int			allocate_len(t_token *tmp, int key);
void		set_fds(t_fd **fds);
const char	**collect_heredoc_delims(t_cmd *cmd, int *out_count);
void		handle_sig_heredoc(int signum);
void		heredoc_child_exit(const char **delims, int wfd, t_hdoc_ctx *ctx);
void		print_heredoc_eof_warning(t_list *mini, const char *delim);
void		eof_signal(t_cmd *cmd, t_list *mini, t_token *tokens);
void		free_after_exe(t_list *mini, t_token *tokens, t_cmd *cmd);
void		err_free(t_list *mini, t_token *tokens);
void		wait_for_children(pid_t last_pid, t_list *mini);
t_cmd		*ft_data_set(t_fd_data *fd, pid_t *last_pid,
				t_cmd *cmd, t_list *mini);
void		parent_post_fork(int *prev_pipe_in, int *pipe_fd,
				int cmd_has_next, int *heredoc_fd);
void		child_close_fds_after_dup(int prev_pipe_in, t_cmd *cmd,
				int *pipe_fd, int heredoc_fd);
void		exec_builtin(t_cmd *head, t_cmd *cmd, t_list *mini);
int			has_input_redirection(t_cmd *cmd);
void		quotes_direc(char *input, t_token_data *d);
int			special_len(char *str, int i);
void		print_list(char *eq, char **env_copy, int j);
char		*quote_del(char *str);
int			all_int(char *str);
void		free_mainp_signal(t_list *mini);
void		exit_frees(t_cmd *cmd, t_list *mini, t_token *tokens);
void		free_for_signal(t_list *mini, t_cmd *cmd, const char **delims);
int			heredoc_ctrl(t_cmd *cmd);
int			ft_heredoc(t_cmd *cmd, t_list *mini);
void		retfd(t_cmd *cmd);
void		apply_redirections(char **redirections, t_fd *fds, t_list *mini);
void		ft_cd(char **args, t_list *mini);
int			ft_exp(t_cmd *input, t_list *mini);
int			ft_unset(char *name, t_list *mini);
void		paths(char **env, t_list *mini);
void		handle_sig(int signum);
int			ft_exit_chk(t_list *mini, char *input, t_cmd *cmd, t_token *tokens);
void		ft_token(char *input, t_token **tokens, t_list *mini, char **env);
void		write_list(t_token *tokens);
void		reset_tokens(t_token *tokens);
t_cmd		*ft_parsing(t_token *tokens, t_list *mini);
void		executer(t_list *mini, t_cmd *cmds, int hdf);
void		ft_cmds(t_list *mini, t_cmd *cmd);
int			syntax_chk(t_token *tokens, t_list *mini);
int			ft_quote_chk(char *inp);
void		ft_echo(t_cmd *cmds, char *input);
char		*exp_dollar(char *str, int quote, t_list *mini);
int			if_has_dollar(char *str);
int			total_len_with_mini(char *str, t_list *mini);
void		ft_pwd(t_list *mini);
void		exec_command(t_cmd *cmd, t_list *mini);
char		*get_full_path(char *cmd, char **paths);
void		ft_env(char **cmds, t_list *mini);
int			is_builtin_command(t_cmd *cmd);
void		print_error(char *err);
int			ft_envlen(char **env);
int			input_chk(char *inp, t_cmd *input);
char		*ft_getenv(char *key, char **env);
char		**copy_env(char **envp);
char		*ft_strcat(char *dest, const char *src);
void		add_token(t_token **tokens, char *value, char *type, int quote);
void		go_add_token(char *word, int *len, t_token **tokens, int quote);
int			get_len(char *input, int i, int len);
int			quotes_len(char *input, int *i, int key);
void		free_all(t_list *mini);
void		free_db(char **str);
void		free_cmd_list(t_cmd *cmd);
void		free_token_list(t_token *head);
int			pass_env(char *str, int i);
void		*special_dlr(char *str, int i, t_list *mini);
void		exit_frees(t_cmd *cmd, t_list *mini, t_token *tokens);

#endif