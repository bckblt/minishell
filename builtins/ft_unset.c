/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 05:55:00 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 06:14:49 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	delete_env(t_list *mini, char *var_name, int var_len, int i)
{
	int		removed;
	char	*to_free;
	int		j;

	j = 0;
	removed = 0;
	while (mini->env[i])
	{
		if (ft_strncmp(mini->env[i], var_name, var_len) == 0)
		{
			j = i;
			to_free = mini->env[i];
			while (mini->env[j + 1])
			{
				mini->env[j] = mini->env[j + 1];
				j++;
			}
			mini->env[j] = NULL;
			free(to_free);
			removed = 1;
			return (removed);
		}
		i++;
	}
	return (removed);
}

int	ft_unset(char *var_name, t_list *mini)
{
	int		i;
	int		var_len;
	int		removed;

	i = 0;
	if (!var_name)
		return (1);
	var_len = ft_strlen(var_name);
	removed = delete_env(mini, var_name, var_len, i);
	if (!removed)
		return (1);
	return (0);
}
