/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_chk.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 11:27:22 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 05:04:58 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	pipe_chk(t_token *tmp)
{
	while (tmp->next)
	{
		if (ft_strcmp(tmp->value, "|") == 0
			&& ft_strcmp(tmp->next->value, "|") == 0)
			return (0);
		if (ft_strcmp(tmp->type, "rdr") == 0
			&& ft_strcmp(tmp->next->value, "|") == 0)
			return (0);
		if (ft_strcmp(tmp->type, "rdr") == 0
			&& ft_strcmp(tmp->next->type, "rdr") == 0)
			return (0);
		tmp = tmp->next;
	}
	if (ft_strcmp(tmp->value, "|") == 0 || ft_strcmp(tmp->type, "rdr") == 0)
		return (0);
	return (1);
}

int	space_chk(char *inp)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(inp);
	while (inp[i] && (inp[i] == ' ' || inp[i] == '\t'))
		i++;
	if (i == len)
		return (0);
	return (1);
}

int	syntax_chk(t_token *tokens, t_list *mini)
{
	t_token	*tmp;
	int		key;

	key = 1;
	tmp = tokens;
	if (!space_chk(mini->input))
		return (0);
	if (ft_strcmp(tmp->type, "word") != 0 && ft_strcmp(tmp->type, "rdr") != 0)
		key = 0;
	if (!pipe_chk(tmp))
	{
		key = 0;
	}
	if (!ft_quote_chk(mini->input))
		key = 0;
	if (!key)
	{
		mini->exit_code = 2;
		print_error(" syntax error\n");
	}
	return (key);
}

void	fd_closer(char *file, t_list *mini)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(file, STDERR_FILENO);
	ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
	mini->exit_code = 1;
	g_signal = 1;
}

void	fd_closer_right(char *file, t_list *mini)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(file, STDERR_FILENO);
	ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
	mini->exit_code = 1;
}
