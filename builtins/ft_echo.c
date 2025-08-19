/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 05:16:03 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 05:30:52 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	spc_chk(char *str)
{
	int	i;

	i = 0;
	while (str[i] != ' ')
		i++;
	i++;
	while (str[i])
	{
		if (str[i] == ' ')
			return (1);
		i++;
	}
	return (0);
}

static void	skip_n(t_cmd *cmds, int *i, int *newline)
{
	if (ft_strncmp("-nn", cmds->command[1], 3) == 0)
	{
		(*i)++;
		(*newline) = 0;
	}
	while (cmds->command[*i] && ft_strcmp("-n", cmds->command[*i]) == 0)
	{
		(*newline) = 0;
		(*i)++;
	}
}

void	ft_echo(t_cmd *cmds, char *input)
{
	int	i;
	int	j;
	int	spc;
	int	newline;

	i = 1;
	j = 0;
	spc = spc_chk(input);
	newline = 1;
	skip_n(cmds, &i, &newline);
	while (cmds->command[i])
	{
		j = 0;
		while (cmds->command[i][j])
			write(1, &cmds->command[i][j++], 1);
		if (cmds->command[i + 1] && cmds->command[i][0] != '\0' && spc != 0)
			write(1, " ", 1);
		i++;
	}
	if (newline)
		write(1, "\n", 1);
}
