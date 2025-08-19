/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_expand.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 06:15:20 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 03:32:42 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*take_env(char *str, int i, t_list *mini)
{
	char	*tmp;
	int		j;
	char	*value;
	int		len;

	j = 0;
	len = pass_env(str, i);
	tmp = malloc(sizeof(char) * len + 1);
	if (!tmp)
		return (NULL);
	if (str[i + 1] == '{')
		i += 2;
	else
		i++;
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_')
		&& str[i] != '"' && str[i] != '}')
		tmp[j++] = str[i++];
	tmp[j] = '\0';
	value = ft_getenv(tmp, mini->env);
	free(tmp);
	if (!value)
		return (ft_strdup(""));
	return (ft_strdup(value));
}

static int	handle_special_dollar(t_expand *data, int i, int j, t_list *mini)
{
	char	*tmp2;
	int		k;

	k = 0;
	if (data->str[i + 1] == '$' || data->str[i + 1] == '?')
	{
		tmp2 = special_dlr(data->str, i, mini);
		while (tmp2[k])
			data->tmp[j++] = tmp2[k++];
		free(tmp2);
		return (j);
	}
	return (-1);
}

static int	handle_env_expansion(t_expand *data, int i, int j, t_list *mini)
{
	char	*tmp2;
	int		k;

	k = 0;
	tmp2 = take_env(data->str, i, mini);
	while (tmp2[k])
		data->tmp[j++] = tmp2[k++];
	free(tmp2);
	return (j);
}

static char	*process_dollar_string(t_expand *data, t_list *mini)
{
	int	i;
	int	j;
	int	new_j;

	i = 0;
	j = 0;
	while (data->str[i])
	{
		if (data->str[i] == '$' && data->str[i + 1] != '\0'
			&& data->str[i + 1] != ' ')
		{
			new_j = handle_special_dollar(data, i, j, mini);
			if (new_j != -1)
			{
				j = new_j;
				i += 2;
				continue ;
			}
			j = handle_env_expansion(data, i, j, mini);
			i = pass_env(data->str, i);
			continue ;
		}
		data->tmp[j++] = data->str[i++];
	}
	return (data->tmp[j] = '\0', data->tmp);
}

char	*exp_dollar(char *str, int quote, t_list *mini)
{
	int			k;
	t_expand	*data;
	char		*res;

	data = malloc(sizeof(t_expand) * 1);
	k = total_len_with_mini(str, mini);
	data->str = ft_strdup(str);
	data->tmp = malloc(sizeof(char) * k + 1);
	if (!data->tmp)
		return (NULL);
	if (if_has_dollar(data->str) == 0 || quote == 1)
	{
		free(data->tmp);
		free(data->str);
		free(data);
		return (str);
	}
	data->tmp = process_dollar_string(data, mini);
	res = ft_strdup(data->tmp);
	free(data->str);
	free(data->tmp);
	free(data);
	return (res);
}
