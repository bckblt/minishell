/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 08:36:16 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 09:12:41 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exec_builtin(t_cmd *head, t_cmd *cmd, t_list *mini)
{
	int	exit_code;

	exit_code = mini->exit_code;
	if (ft_strcmp(cmd->command[0], "cd") == 0)
		ft_cd(cmd->command, mini);
	else if (ft_strcmp(cmd->command[0], "echo") == 0)
		ft_echo(cmd, mini->input);
	else if (ft_strcmp(cmd->command[0], "pwd") == 0)
		ft_pwd(mini);
	else if (ft_strcmp(cmd->command[0], "export") == 0)
		ft_exp(cmd, mini);
	else if (ft_strcmp(cmd->command[0], "unset") == 0)
		ft_unset(cmd->command[1], mini);
	else if (ft_strcmp(cmd->command[0], "env") == 0)
		ft_env(cmd->command, mini);
	exit_code = mini->exit_code;
	if (cmd->redirections)
		retfd(cmd);
	free_all(mini);
	free_db(mini->env);
	free(mini);
	free_cmd_list(head);
	exit(exit_code);
}

int	heredoc_ctrl(t_cmd *cmd)
{
	t_cmd	*tmp;
	int		i;

	tmp = cmd;
	i = 0;
	while (tmp)
	{
		if (!tmp->redirections)
		{
			tmp = tmp->next;
			continue ;
		}
		while (tmp->redirections[i])
		{
			if (ft_strcmp(tmp->redirections[i], "<<") == 0)
			{
				g_signal = 2;
				return (1);
			}
			i += 2;
		}
		tmp = tmp->next;
	}
	return (0);
}

int	has_input_redirection(t_cmd *cmd)
{
	int	i;

	i = 0;
	if (!cmd->redirections)
		return (0);
	while (cmd->redirections[i])
	{
		if (ft_strcmp(cmd->redirections[i], "<") == 0)
			return (1);
		i += 2;
	}
	return (0);
}

void	builtin_exe(t_list *mini, t_cmd *cmds)
{
	if (ft_strcmp(cmds->command[0], "exit") == 0)
		return ;
	if (ft_strcmp(cmds->command[0], "echo") == 0)
		ft_echo(cmds, mini->input);
	if (ft_strcmp(cmds->command[0], "pwd") == 0)
		ft_pwd(mini);
	if (ft_strcmp(cmds->command[0], "cd") == 0)
		ft_cd(cmds->command, mini);
	if (ft_strcmp(cmds->command[0], "export") == 0)
		ft_exp(cmds, mini);
	if (ft_strcmp(cmds->command[0], "unset") == 0)
		ft_unset(cmds->command[1], mini);
	if (ft_strcmp(cmds->command[0], "env") == 0)
		ft_env(cmds->command, mini);
	if (cmds->redirections)
		retfd(cmds);
}

void	executer(t_list *mini, t_cmd *cmds, int hfd)
{
	if (is_builtin_command(cmds) && !cmds->next)
	{
		hfd = -1;
		if (cmds->redirections || heredoc_ctrl(cmds))
		{
			if (heredoc_ctrl(cmds))
			{
				hfd = ft_heredoc(cmds, mini);
				if (hfd != -1)
				{
					if (cmds->fd->stdin == 0)
						cmds->fd->stdin = dup(STDIN_FILENO);
					dup2(hfd, STDIN_FILENO);
					close(hfd);
				}
			}
			apply_redirections(cmds->redirections, cmds->fd, mini);
			if (mini->exit_code == 1)
				return (retfd(cmds), (void) NULL);
		}
		return (builtin_exe(mini, cmds), (void) NULL);
	}
	else
		ft_cmds(mini, cmds);
}
