/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_command.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 14:58:34 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 14:59:53 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_directory(const char *path)
{
	struct stat	path_stat;

	if (stat(path, &path_stat) != 0)
		return (0);
	return (S_ISDIR(path_stat.st_mode));
}

static void	exec_c_free(t_cmd *cmd, t_list *mini, char *full_path)
{
	if (full_path)
		free(full_path);
	free_all(mini);
	free_db(mini->env);
	free(mini);
	free_cmd_list(cmd);
}

static void	error_write(char *first, char *val, char *second)
{
	ft_putstr_fd(first, 2);
	ft_putstr_fd(val, 2);
	ft_putstr_fd(second, 2);
}

static void	exec_command_utils(char *full_path,
	char **args, t_cmd *cmd, t_list *mini)
{
	if (!full_path)
	{
		error_write("minishell: ", args[0], ": command not found\n");
		exec_c_free(cmd, mini, full_path);
		exit(127);
	}
	if (is_directory(full_path))
	{
		error_write("minishell: ", args[0], ": Is a directory\n");
		exec_c_free(cmd, mini, full_path);
		exit(126);
	}
	if (access(full_path, F_OK) != 0)
	{
		error_write("minishell: ", args[0],
			": No such file or directory\n");
		exec_c_free(cmd, mini, full_path);
		exit(127);
	}
	if (access(full_path, X_OK) != 0)
	{
		error_write("minishell: ", args[0], ": Permission denied\n");
		exec_c_free(cmd, mini, full_path);
		exit(126);
	}	
}

void	exec_command(t_cmd *cmd, t_list *mini)
{
	char	**args;
	char	*full_path;

	full_path = NULL;
	args = cmd->command;
	if (!args || !args[0] || args[0][0] == '\0')
		return ;
	if (!mini->path)
	{
		if (access(args[0], X_OK) == 0)
			full_path = args[0];
		else
		{
			error_write("minishell: ", args[0], ": No such file or directory\n");
			exec_c_free(cmd, mini, full_path);
			exit(127);
		}
	}
	else
		full_path = get_full_path(args[0], mini->paths);
	exec_command_utils(full_path, args, cmd, mini);
	execve(full_path, args, mini->env);
	error_write("minishell: ", args[0], ": execution failed\n");
	exec_c_free(cmd, mini, full_path);
	exit(1);
}
