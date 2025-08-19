/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 05:31:46 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 07:26:03 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	all_int(char *str)
{
	int	i;

	i = 5;
	while (((str[i] >= '0' && str[i] <= '9') || str[i] == '+' || str[i] == '-')
		&& str[i])
	{
		i++;
		if (i > 15)
			return (0);
	}
	if (str[i])
		return (0);
	return (1);
}

char	*quote_del(char *str)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	j = 0;
	tmp = malloc(sizeof(char) * ft_strlen(str) + 1);
	if (!tmp)
		return (NULL);
	while (str[i])
	{
		if (str[i] == '\"')
			i++;
		tmp[j] = str[i];
		j++;
		i++;
	}
	tmp[j] = '\0';
	return (tmp);
}

void	print_list(char *eq, char **env_copy, int j)
{
	if (eq)
	{
		write(1, "declare -x ", 11);
		write(1, env_copy[j], eq - env_copy[j]);
		write(1, "=\"", 2);
		write(1, eq + 1, ft_strlen(eq + 1));
		write(1, "\"\n", 2);
	}
	else
	{
		write(1, "declare -x ", 11);
		write(1, env_copy[j], ft_strlen(env_copy[j]));
		write(1, "\n", 1);
	}
}

int	special_len(char *str, int i)
{
	while (str[i] == '$')
		i++;
	return (i * 8);
}
