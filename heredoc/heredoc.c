/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 11:54:27 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 04:16:21 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	write_expanded_line_if_last(int is_last,
	int wfd, char *line, t_hdoc_ctx *ctx)
{
	char	*expanded;

	expanded = line;
	if (!is_last)
		return ;
	if (ctx->cmd->quote_num != 2 && ctx->cmd->quote_num != 1)
		expanded = exp_dollar(line, 0, ctx->mini);
	write(wfd, expanded, ft_strlen(expanded));
	write(wfd, "\n", 1);
	if (expanded != line)
		free(expanded);
}

static void	process_one_heredoc(const char *delim,
	int is_last, int wfd, t_hdoc_ctx *ctx)
{
	char	*line;

	ctx->del = delim;
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			print_heredoc_eof_warning(ctx->mini, delim);
			break ;
		}
		if (ft_strcmp(line, (char *)delim) == 0)
		{
			free(line);
			break ;
		}
		write_expanded_line_if_last(is_last, wfd, line, ctx);
		free(line);
	}
}

static void	child_read_all_heredocs(const char **delims,
	int hcount, int *fds, t_hdoc_ctx *ctx)
{
	int	d;

	d = 0;
	signal(SIGINT, handle_sig_heredoc);
	close(fds[0]);
	while (d < hcount)
	{
		process_one_heredoc(delims[d], d == hcount - 1, fds[1], ctx);
		d++;
	}
	heredoc_child_exit(delims, fds[1], ctx);
}

static int	parent_wait_heredoc(pid_t pid, int *fds,
	t_list *mini, const char **delims)
{
	int	status;

	signal(SIGINT, SIG_IGN);
	close(fds[1]);
	waitpid(pid, &status, 0);
	free((void *)delims);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		close(fds[0]);
		mini->exit_code = 130;
		g_signal = 2;
		signal(SIGINT, handle_sig);
		return (-1);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
	{
		close(fds[0]);
		mini->exit_code = WEXITSTATUS(status);
		signal(SIGINT, handle_sig);
		return (-1);
	}
	signal(SIGINT, handle_sig);
	return (fds[0]);
}

int	ft_heredoc(t_cmd *cmd, t_list *mini)
{
	int			fds[2];
	pid_t		pid;
	const char	**delims;
	int			hcount;
	t_hdoc_ctx	ctx;

	delims = collect_heredoc_delims(cmd, &hcount);
	free_for_signal(NULL, NULL, delims);
	if (hcount == 0)
		return (-1);
	if (pipe(fds) == -1)
	{
		ft_putstr_fd("minishell: pipe error\n", STDERR_FILENO);
		free((void *)delims);
		return (-1);
	}
	pid = fork();
	ctx.mini = mini;
	ctx.cmd = cmd;
	if (pid == 0)
		child_read_all_heredocs(delims, hcount, fds, &ctx);
	return (parent_wait_heredoc(pid, fds, mini, delims));
}
