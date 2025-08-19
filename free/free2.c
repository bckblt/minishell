/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 09:28:34 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 15:07:08 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	err_free(t_list *mini, t_token *tokens)
{
	free(mini->input);
	mini->input = NULL;
	free_token_list(tokens);
	free_all(mini);
}

void	free_after_exe(t_list *mini, t_token *tokens, t_cmd *cmd)
{
	free_cmd_list(cmd);
	free_all(mini);
	mini->input = NULL;
	cmd = NULL;
	tokens = NULL;
}

void	free_token_list(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens;
		tokens = tokens->next;
		if (tmp->value)
		{
			free(tmp->value);
			tmp->value = NULL;
		}
		if (tmp->type)
		{
			free(tmp->type);
			tmp->type = NULL;
		}
		free(tmp);
	}
	tokens = NULL;
}
