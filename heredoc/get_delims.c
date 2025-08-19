/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_delims.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 13:55:42 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 14:45:08 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	delims_count(t_cmd *cmd, int *out_count)
{
	int		count;
	int		i;
	t_cmd	*tmp;

	count = 0;
	tmp = cmd;
	while (tmp)
	{
		if (tmp->redirections)
		{
			i = 0;
			while (tmp->redirections[i])
			{
				if (ft_strcmp(tmp->redirections[i], "<<") == 0)
					count++;
				i += 2;
			}
		}
		tmp = tmp->next;
	}
	if (out_count)
		*out_count = count;
	return (count);
}

static const char	**get_delims(t_cmd *cmd, const char **arr, int *idx)
{
	t_cmd	*n;
	int		i;

	i = 0;
	n = cmd;
	while (n)
	{
		if (n->redirections)
		{
			i = 0;
			while (n->redirections[i])
			{
				if (ft_strcmp(n->redirections[i], "<<") == 0
					&& n->redirections[i + 1])
					arr[(*idx)++] = n->redirections[i + 1];
				i += 2;
			}
		}
		n = n->next;
	}
	arr[*idx] = NULL;
	return (arr);
}

const char	**collect_heredoc_delims(t_cmd *cmd, int *out_count)
{
	const char	**arr;
	int			idx;
	int			n_delims;

	n_delims = delims_count(cmd, out_count);
	if (n_delims <= 0)
	{
		if (out_count)
			*out_count = 0;
		return (NULL);
	}
	arr = malloc(sizeof(*arr) * (n_delims + 1));
	if (!arr)
		return (NULL);
	idx = 0;
	arr = get_delims(cmd, arr, &idx);
	if (out_count)
		*out_count = idx;
	return (arr);
}
