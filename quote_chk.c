/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_chk.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 14:31:59 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 14:32:49 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	single_quote_chk(char *inp, int i)
{
	while (inp[i])
	{
		i++;
		if (inp[i] == '\'')
			return (i);
	}
	return (-1);
}

int	double_quote_chk(char *inp, int i)
{
	while (inp[i])
	{
		i++;
		if (inp[i] == '\"')
			return (i);
	}
	return (-1);
}

int	ft_quote_chk(char *inp)
{
	int	i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '\'')
		{
			i = single_quote_chk(inp, i);
			if (i == -1)
				return (0);
		}
		if (inp[i] == '"')
		{
			i = double_quote_chk(inp, i);
			if (i == -1)
				return (0);
		}
		i++;
	}
	return (1);
}
