/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 09:15:11 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 05:01:56 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_full_path(char *cmd, char **paths)
{
	char	*tmp;
	char	*full_path;
	int		i;

	i = 0;
	if (!cmd || !paths)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	while (paths[i])
	{
		tmp = ft_strjoin(paths[i], "/");
		full_path = ft_strjoin(tmp, cmd);
		free(tmp);
		if (access(full_path, F_OK) == 0)
			return (full_path);
		free(full_path);
		i++;
	}
	return (NULL);
}

void	parent_post_fork(int *prev_pipe_in, int *pipe_fd,
	int cmd_has_next, int *heredoc_fd)
{
	if (*prev_pipe_in != -1)
		close(*prev_pipe_in);
	if (*heredoc_fd != -1)
	{
		close(*heredoc_fd);
		*heredoc_fd = -1;
	}
	if (cmd_has_next)
	{
		close(pipe_fd[1]);
		*prev_pipe_in = pipe_fd[0];
	}
}

void	child_close_fds_after_dup(int prev_pipe_in,
	t_cmd *cmd, int *pipe_fd, int heredoc_fd)
{
	if (prev_pipe_in != -1)
		close(prev_pipe_in);
	if (cmd->next)
	{
		close(pipe_fd[0]);
		close(pipe_fd[1]);
	}
	if (heredoc_fd != -1)
		close(heredoc_fd);
}

t_cmd	*ft_data_set(t_fd_data *fd, pid_t *last_pid,
	t_cmd *cmd, t_list *mini)
{
	t_cmd	*head;

	fd->heredoc_fd = -1;
	fd->prev_pipe_in = -1;
	(*last_pid) = -1;
	head = cmd;
	g_signal = 1;
	if (heredoc_ctrl(cmd))
		fd->heredoc_fd = ft_heredoc(cmd, mini);
	signal(SIGQUIT, handler_for_child);
	return (head);
}

void	wait_for_children(pid_t last_pid, t_list *mini)
{
	int		status;
	pid_t	wpid;

	wpid = wait(&status);
	while (wpid > 0)
	{
		if (wpid == last_pid && WIFEXITED(status))
			mini->exit_code = WEXITSTATUS(status);
		g_signal = 0;
		if (mini->exit_code == 1)
		{
			rl_on_new_line();
			rl_replace_line("", 0);
		}
		wpid = wait(&status);
	}
}
