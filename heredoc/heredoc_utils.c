/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 13:10:51 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 14:43:46 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	heredoc_child_exit(const char **delims, int wfd, t_hdoc_ctx *ctx)
{
	close(wfd);
	free((void *)delims);
	exit_frees(ctx->cmd, ctx->mini, NULL);
	exit(0);
}

void	print_heredoc_eof_warning(t_list *mini, const char *delim)
{
	char	*str;

	str = ft_itoa(mini->command_c);
	ft_putstr_fd("minishell: warning: here-document at line ", 2);
	ft_putstr_fd(str, 2);
	ft_putstr_fd(" delimited by end-of-file (wanted `", 2);
	ft_putstr_fd((char *)delim, 2);
	ft_putstr_fd("')\n", 2);
	free(str);
}

void	handle_sig_heredoc(int signum)
{
	if (signum == SIGINT)
	{
		write(2, "\n", 1);
		free_for_signal(NULL, NULL, NULL);
		exit(130);
	}
}
