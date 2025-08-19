/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 14:36:08 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 05:04:11 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_cmd_alloc(t_cmd **cmd, t_token *tokens)
{
	(*cmd)->command = ft_calloc(allocate_len(tokens, 1) + 1, sizeof(char *));
	if (allocate_len(tokens, 2) != 0)
		(*cmd)->redirections = ft_calloc(allocate_len(tokens, 2) + 1,
				sizeof(char *));
}

static void	handle_word_token(t_cmd **cmd, t_token **tokens,
	t_list *mini, int *i)
{
	char	*old_value;
	char	*expanded;

	if (if_has_dollar((*tokens)->value) && !ft_strcmp((*tokens)->type, "word"))
	{
		old_value = (*tokens)->value;
		expanded = exp_dollar((*tokens)->value, (*tokens)->quote_num, mini);
		if (expanded != old_value)
		{
			(*tokens)->value = expanded;
			free(old_value);
		}
	}
	if (ft_strcmp((*tokens)->value, "") != 0)
		(*cmd)->command[(*i)++] = ft_strdup((*tokens)->value);
	(*cmd)->quote_num = (*tokens)->quote_num;
	*tokens = (*tokens)->next;
}

static void	handle_rdr_token(t_cmd **cmd, t_token **tokens, int *j)
{
	(*cmd)->redirections[(*j)++] = ft_strdup((*tokens)->value);
	*tokens = (*tokens)->next;
	(*cmd)->quote_num = (*tokens)->quote_num;
	(*cmd)->redirections[(*j)++] = ft_strdup((*tokens)->value);
	*tokens = (*tokens)->next;
}

void	parse_command(t_cmd **cmd, t_token **tokens, t_list *mini)
{
	int		i;
	int		j;
	t_token	*tmp;

	i = 0;
	j = 0;
	tmp = *tokens;
	init_cmd_alloc(cmd, tmp);
	while (*tokens && ft_strcmp((*tokens)->type, "pipe") != 0)
	{
		if (!ft_strcmp((*tokens)->type, "word"))
			handle_word_token(cmd, tokens, mini, &i);
		else if (!ft_strcmp((*tokens)->type, "rdr"))
			handle_rdr_token(cmd, tokens, &j);
	}
}

t_cmd	*ft_parsing(t_token *tokens, t_list *mini)
{
	t_cmd	*head;
	t_cmd	*last;
	t_cmd	*cmd;
	t_fd	*fds;

	head = NULL;
	last = NULL;
	while (tokens)
	{
		cmd = ft_calloc(1, sizeof(t_cmd));
		fds = ft_calloc(1, sizeof(t_fd));
		if (!cmd || !fds)
			return (NULL);
		set_fds(&fds);
		cmd->fd = fds;
		parse_command(&cmd, &tokens, mini);
		if (!head)
			head = cmd;
		else
			last->next = cmd;
		last = cmd;
		if (tokens && !strcmp(tokens->type, "pipe"))
			tokens = tokens->next;
	}
	return (reset_tokens(tokens), head);
}
