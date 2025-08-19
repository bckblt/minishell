/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 10:55:12 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 15:09:44 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_sig(int signum)
{
	(void)signum;
	if (g_signal == 0)
	{
		write(2, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
		g_signal = 130;
		free_mainp_signal(NULL);
	}
	else if (g_signal == 1)
	{
		write(2, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
	}
	else if (g_signal == 2)
	{
		write(2, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
}

int	is_builtin_command(t_cmd *cmd)
{
	if (!cmd)
		return (0);
	return (ft_strncmp(cmd->command[0], "cd", 2) == 0
		|| ft_strncmp(cmd->command[0], "echo", 4) == 0
		|| ft_strncmp(cmd->command[0], "pwd", 3) == 0
		|| ft_strncmp(cmd->command[0], "export", 6) == 0
		|| ft_strncmp(cmd->command[0], "unset", 5) == 0
		|| ft_strncmp(cmd->command[0], "env", 3) == 0);
}

void	print_error(char *err)
{
	int	i;

	i = 0;
	while (err[i])
	{
		write(2, &err[i], 1);
		i++;
	}
}

char	**copy_env(char **envp)
{
	int		i;
	char	**copy;

	i = 0;
	while (envp[i])
		i++;
	copy = malloc(sizeof(char *) * (i + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (envp[i])
	{
		copy[i] = ft_strdup(envp[i]);
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

void	reset_tokens(t_token *tokens)
{
	t_token	*tmp;

	if (tokens)
	{
		while (tokens)
		{
			tmp = tokens->next;
			free(tokens->value);
			free(tokens->type);
			free(tokens);
			tokens = tmp;
		}
	}
}
