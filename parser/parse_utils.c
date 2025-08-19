/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 14:38:11 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 14:38:53 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_fds(t_fd **fds)
{
	(*fds)->stdin = 0;
	(*fds)->stdout = 0;
	(*fds)->stderr = 0;
	(*fds)->heredoc_fd = -1;
	(*fds)->prev_pipe_in = -1;
}

int	allocate_len(t_token *tmp, int key)
{
	int	cmd_len;
	int	redir_len;

	cmd_len = 0;
	redir_len = 0;
	while (tmp && ft_strcmp(tmp->type, "pipe") != 0)
	{
		if (!ft_strcmp(tmp->type, "word"))
			cmd_len++;
		else if (!ft_strcmp(tmp->type, "rdr"))
			redir_len += 2;
		tmp = tmp->next;
	}
	if (key == 1)
		return (cmd_len);
	else
		return (redir_len);
}
