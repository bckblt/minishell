/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 07:25:10 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 07:26:50 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	if_has_dollar(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
			return (1);
		i++;
	}
	return (0);
}

void	*special_dlr(char *str, int i, t_list *mini)
{
	char	str_pid[1024];
	char	*str_tmp;
	int		fd;
	int		j;

	j = 0;
	if (str[i + 1] == '$')
	{
		fd = open("/proc/self/stat", O_RDONLY);
		read(fd, str_pid, sizeof(str_pid));
		while (str_pid[j] != ' ')
			j++;
		str_tmp = malloc(sizeof(char) * (j + 1));
		j = 0;
		while (str_pid[j] && str_pid[j] != ' ')
		{
			str_tmp[j] = str_pid[j];
			j++;
		}
		return (str_tmp[j] = '\0', str_tmp);
	}
	else
		return (ft_itoa(mini->exit_code));
}

int	pass_env(char *str, int i)
{
	if (str[i + 1] == '{')
		i += 2;
	else
		i += 1;
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_') && str[i] != '$')
		i++;
	if (str[i] == '}')
		i++;
	return (i);
}

int	get_env_len_with_mini(char *str, int i, t_list *mini)
{
	int		start;
	char	env_name[256];
	int		j;
	char	*value;

	start = i + 1;
	j = 0;
	while (str[start] && (ft_isalnum(str[start]) || str[start] == '_'))
		env_name[j++] = str[start++];
	env_name[j] = '\0';
	value = ft_getenv(env_name, mini->env);
	if (!value)
		return (0);
	return (ft_strlen(value));
}

int	total_len_with_mini(char *str, t_list *mini)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	if (str[i + 1] == '$' || str[i + 1] == '?')
		return (special_len(str, i));
	while (str[i])
	{
		if (str[i] == '$')
		{
			len += get_env_len_with_mini(str, i, mini);
			i++;
			while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
				i++;
		}
		else
		{
			len++;
			i++;
		}
	}
	return (len + 1);
}
