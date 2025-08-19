/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frees.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 05:29:10 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 14:34:08 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_frees(t_cmd *cmd, t_list *mini, t_token *tokens)
{
	free_cmd_list(cmd);
	if (tokens)
		free_token_list(tokens);
	free_all(mini);
	if (mini->env)
	{
		free_db(mini->env);
		mini->env = NULL;
	}
	free(mini);
}

void	retfd(t_cmd *cmd)
{
	t_fd	*fd;

	fd = cmd->fd;
	if (fd->stdout != 0)
	{
		dup2(fd->stdout, STDOUT_FILENO);
		close(fd->stdout);
	}
	if (fd->stdin != 0)
	{
		dup2(fd->stdin, STDIN_FILENO);
		close(fd->stdin);
	}
	if (fd->stderr != 0)
	{
		dup2(fd->stderr, STDERR_FILENO);
		close(fd->stderr);
	}
}

void	free_db(char **str)
{
	int	i;

	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		free(str[i]);
		str[i] = NULL;
		i++;
	}
	free(str);
	str = NULL;
}

void	free_all(t_list *mini)
{
	if (!mini)
		return ;
	if (mini->paths)
	{
		free_db(mini->paths);
		mini->paths = NULL;
	}
	if (mini->path)
	{
		free(mini->path);
		mini->path = NULL;
	}
	if (mini->home)
	{
		free(mini->home);
		mini->home = NULL;
	}
}

void	free_cmd_list(t_cmd *cmd)
{
	t_cmd	*tmp;

	while (cmd)
	{
		tmp = cmd->next;
		if (cmd->command)
			free_db(cmd->command);
		if (cmd->redirections)
			free_db(cmd->redirections);
		if (cmd->fd)
		{
			free(cmd->fd);
			cmd->fd = NULL;
		}
		free(cmd);
		cmd = NULL;
		cmd = tmp;
	}
	cmd = NULL;
}
