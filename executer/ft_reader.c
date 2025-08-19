/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_reader.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 08:52:01 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 05:02:17 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handler_for_child(int signum)
{
	(void)signum;
	ft_putstr_fd("Quit (core dumped)\n", 2);
	g_signal = 4;
	return ;
}

static void	child_setup_pipes_and_input(t_cmd *cmd, t_fd_data *fd)
{
	int	has_input_redir;

	has_input_redir = has_input_redirection(cmd);
	if (fd->prev_pipe_in != -1 && !has_input_redir && fd->heredoc_fd == -1)
		dup2(fd->prev_pipe_in, STDIN_FILENO);
	if (cmd->next)
		dup2(fd->pipe_fd[1], STDOUT_FILENO);
}

static void	child_apply_redirs_or_exit(t_cmd *cmd,
	t_list *mini, t_fd_data *fd, t_cmd *head)
{
	if (!cmd->redirections)
		return ;
	apply_redirections(cmd->redirections, cmd->fd, mini);
	if (mini->exit_code == 1)
	{
		if (fd->prev_pipe_in != -1)
			close(fd->prev_pipe_in);
		if (cmd->next)
		{
			close(fd->pipe_fd[0]);
			close(fd->pipe_fd[1]);
		}
		if (fd->heredoc_fd != -1)
			close(fd->heredoc_fd);
		free_all(mini);
		free_db(mini->env);
		free(mini->input);
		free(mini);
		free_cmd_list(head);
		exit(1);
	}
}

static void	child_finalize_and_exec(t_cmd *head,
	t_cmd *cmd, t_list *mini, t_fd_data *fd)
{
	int	exit_code;

	exit_code = mini->exit_code;
	if (fd->heredoc_fd != -1)
		dup2(fd->heredoc_fd, STDIN_FILENO);
	child_close_fds_after_dup(fd->prev_pipe_in, cmd,
		fd->pipe_fd, fd->heredoc_fd);
	if (is_builtin_command(cmd))
		exec_builtin(head, cmd, mini);
	else
		exec_command(cmd, mini);
	free_all(mini);
	free_db(mini->env);
	free(mini);
	free_cmd_list(head);
	exit(exit_code);
}

void	ft_cmds(t_list *mini, t_cmd *cmd)
{
	t_fd_data	fd;
	pid_t		last_pid;
	t_cmd		*head;
	pid_t		pid;

	head = ft_data_set(&fd, &last_pid, cmd, mini);
	if (fd.heredoc_fd == -1 && g_signal == 2)
		return (rl_replace_line("", 0), (void) NULL);
	while (cmd)
	{
		if (cmd->next)
			pipe(fd.pipe_fd);
		pid = fork();
		if (pid == 0)
		{
			child_setup_pipes_and_input(cmd, &fd);
			child_apply_redirs_or_exit(cmd, mini, &fd, head);
			child_finalize_and_exec(head, cmd, mini, &fd);
		}
		last_pid = pid;
		parent_post_fork(&fd.prev_pipe_in, fd.pipe_fd,
			cmd->next != NULL, &fd.heredoc_fd);
		cmd = cmd->next;
	}
	wait_for_children(last_pid, mini);
}
