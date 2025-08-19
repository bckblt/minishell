/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 13:39:17 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 15:12:10 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	apply_right_rdr(char *file, t_fd *fds, t_list *mini)
{
	int	fd2;

	fd2 = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd2 == -1)
	{
		fd_closer_right(file, mini);
		return (0);
	}
	if (fds->stdout == 0)
		fds->stdout = dup(STDOUT_FILENO);
	dup2(fd2, STDOUT_FILENO);
	close(fd2);
	return (1);
}

int	apply_append(char *file, t_fd *fds, t_list *mini)
{
	int	fd2;

	fd2 = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd2 == -1)
	{
		fd_closer_right(file, mini);
		return (0);
	}
	if (fds->stdout == 0)
		fds->stdout = dup(STDOUT_FILENO);
	dup2(fd2, STDOUT_FILENO);
	close(fd2);
	return (1);
}

int	apply_left_rdr(char *file, t_fd *fds, t_list *mini)
{
	int	fd2;

	fd2 = open(file, O_RDONLY);
	if (fd2 == -1)
	{
		fd_closer(file, mini);
		return (0);
	}
	if (fds->stdin == 0)
		fds->stdin = dup(STDIN_FILENO);
	dup2(fd2, STDIN_FILENO);
	close(fd2);
	return (1);
}

void	apply_redirections(char **redirections, t_fd *fds, t_list *mini)
{
	int		i;

	i = 0;
	while (redirections[i])
	{
		if (ft_strcmp(redirections[i], ">") == 0)
		{
			if (!apply_right_rdr(redirections[i + 1], fds, mini))
				return ;
		}
		else if (ft_strcmp(redirections[i], ">>") == 0)
		{
			if (!apply_append(redirections[i + 1], fds, mini))
				return ;
		}
		else if (ft_strcmp(redirections[i], "<") == 0)
		{
			if (!apply_left_rdr(redirections[i + 1], fds, mini))
				return ;
		}
		i += 2;
	}
}
