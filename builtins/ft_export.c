/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 05:37:39 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 06:09:49 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_short(char **env)
{
	int		i;
	int		j;
	char	*temp;

	i = 0;
	if (!env)
		return (1);
	while (env[i] && env[i + 1])
	{
		j = i + 1;
		while (env[j])
		{
			if (ft_strcmp(env[i], env[j]) > 0)
			{
				temp = env[i];
				env[i] = env[j];
				env[j] = temp;
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	only_exp(char **env, t_list *mini)
{
	char	**env_copy;
	char	*equal;
	int		j;

	env_copy = copy_env(env);
	ft_short(env_copy);
	j = 0;
	while (env_copy[j])
	{
		equal = ft_strchr(env_copy[j], '=');
		print_list(equal, env_copy, j);
		free(env_copy[j]);
		j++;
	}
	free(env_copy);
	mini->exit_code = 0;
	return (0);
}

void	update_list(t_list *mini, int index, char **inp)
{
	int		len;
	int		i;
	char	**new_env;

	i = 0;
	len = ft_envlen(mini->env);
	new_env = malloc(sizeof(char *) * (len + 2));
	if (!new_env)
		return ;
	while (mini->env[i])
	{
		new_env[i] = ft_strdup(mini->env[i]);
		i++;
	}
	new_env[i] = ft_strdup(inp[index]);
	new_env[i + 1] = NULL;
	free_db(mini->env);
	mini->env = new_env;
}

void	set_env(t_list *mini, char *eq, int index, char **inp)
{
	int		i;
	int		eq_int;
	int		updated;

	updated = 0;
	if (eq != NULL)
		eq_int = eq - inp[index];
	else
		eq_int = ft_strlen(inp[index]);
	i = 0;
	while (mini->env[i])
	{
		if (ft_strncmp(mini->env[i], inp[index], eq_int) == 0)
		{
			free(mini->env[i]);
			mini->env[i] = ft_strdup(inp[index]);
			updated = 1;
			break ;
		}
		i++;
	}
	if (!updated)
		update_list(mini, index, inp);
	mini->exit_code = 0;
}

int	ft_exp(t_cmd *input, t_list *mini)
{
	char	*eq;
	int		updated;
	int		i;

	i = 1;
	eq = NULL;
	updated = 0;
	if (!input->command[1])
	{
		only_exp(mini->env, mini);
		return (0);
	}
	while (input->command[i])
	{
		if (!input_chk(input->command[i], input))
		{
			print_error(" not a valid identifier\n");
			mini->exit_code = 1;
			return (0);
		}
		eq = ft_strchr(input->command[i], '=');
		set_env(mini, eq, i, input->command);
		i++;
	}
	return (0);
}
