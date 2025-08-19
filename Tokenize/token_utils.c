/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 08:04:53 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 08:05:25 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	go_add_token(char *word, int *len, t_token **tokens, int quote)
{
	word[*len] = '\0';
	add_token(tokens, word, "word", quote);
	*len = 0;
}

void	add_token(t_token **tokens, char *value, char *type, int quote)
{
	t_token	*new_node;
	t_token	*tmp;

	new_node = malloc(sizeof(t_token));
	if (!new_node)
		return ;
	new_node->type = ft_strdup(type);
	new_node->value = ft_strdup(value);
	new_node->quote_num = quote;
	new_node->next = NULL;
	if (*tokens == NULL)
		*tokens = new_node;
	else
	{
		tmp = *tokens;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new_node;
	}
}

int	quotes_len(char *input, int *i, int key)
{
	int	len;
	int	a;

	len = 0;
	a = *i;
	if (key == 1)
	{
		a++;
		while (input[a] && input[a] != '\'')
		{
			a++;
			len++;
		}
	}
	else
	{
		a++;
		while (input[a] && input[a] != '"')
		{
			a++;
			len++;
		}
	}
	return (len);
}

void	get_single_len(char *input, int *len, int *i)
{
	(*i)++;
	while (input[*i] && input[*i] != '\'')
	{
		(*len)++;
		(*i)++;
	}
	if (input[*i] == '\'')
		(*i)++;
}

int	get_len(char *input, int i, int len)
{
	while (input[i])
	{
		if (input[i] == '"')
		{
			i++;
			while (input[i] && input[i] != '"')
			{
				len++;
				i++;
			}
			if (input[i] == '"')
				i++;
			continue ;
		}
		if (input[i] == '\'')
		{
			get_single_len(input, &len, &i);
			continue ;
		}
		len++;
		i++;
	}
	return (len);
}
