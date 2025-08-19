/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_signal.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 15:06:22 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 15:14:12 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_for_signal(t_list *mini, t_cmd *cmd, const char **delims)
{
	static t_cmd		*cmdtmp;
	static t_list		*minitmp;
	static const char	**delimstmp;

	if (g_signal == 130)
	{
		mini->exit_code = 130;
		g_signal = 0;
	}
	if (delims)
		return (delimstmp = delims, (void) NULL);
	if (mini || cmd)
		return (minitmp = mini, cmdtmp = cmd, (void) NULL);
	else
	{
		free((void *)delimstmp);
		free_cmd_list(cmdtmp);
		free_all(minitmp);
		free_db(minitmp->env);
		free(minitmp);
		return ;
	}
}

void	free_mainp_signal(t_list *mini)
{
	static t_list	*minitmp;

	if (mini)
		minitmp = mini;
	if (g_signal == 130)
		minitmp->exit_code = 130;
	g_signal = 0;
}

void	eof_signal(t_cmd *cmd, t_list *mini, t_token *tokens)
{
	printf("exit\n");
	rl_clear_history();
	exit_frees(cmd, mini, tokens);
	exit(0);
}
