/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenize.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 07:28:28 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 08:03:14 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_operator(char *input, int *i, t_token **tokens)
{
	if (!input[*i])
		return (0);
	if (input[*i] == '>' && input[*i + 1] && input[*i + 1] == '>')
	{
		add_token(tokens, ">>", "rdr", 0);
		return (*i += 2, 1);
	}
	else if (input[*i] == '<' && input[*i + 1] && input[*i + 1] == '<')
	{
		add_token(tokens, "<<", "rdr", 0);
		return (*i += 2, 1);
	}
	else if (input[*i] == '>')
	{
		add_token(tokens, ">", "rdr", 0);
		return ((*i)++, 1);
	}
	else if (input[*i] == '<')
	{
		add_token(tokens, "<", "rdr", 0);
		return ((*i)++, 1);
	}
	return (0);
}

int	skip_space_and_operators(char *input, int *i, t_token **tokens)
{
	while (input[*i] == ' ' || input[*i] == '\t')
		(*i)++;
	if (is_operator(input, i, tokens))
		return (1);
	if (input[*i] == '|')
	{
		add_token(tokens, "|", "pipe", 0);
		(*i)++;
		return (1);
	}
	return (0);
}

void	fill_word(char *input, t_token_data *d)
{
	if (input[d->i] == '\'' || input[d->i] == '"')
	{
		quotes_direc(input, d);
	}
	else
	{
		if (input[d->i] == '$' && (d->i == 0 || input[d->i + 1] == '\0'))
			d->quote = 2;
		d->word[d->len++] = input[d->i++];
	}	
}

void	ft_token(char *input, t_token **tokens, t_list *mini, char **env)
{
	t_token_data	*d;

	paths(env, mini);
	d = malloc(sizeof(t_token_data) * 1);
	d->i = 0;
	d->len = 0;
	d->quote = 0;
	d->word = malloc(sizeof(char) * get_len(input, 0, 0) + 1);
	while (input[d->i])
	{
		if (skip_space_and_operators(input, &d->i, tokens))
			continue ;
		else
		{
			d->quote = 0;
			while (input[d->i] && input[d->i] != ' ' && input[d->i] != '\t'
				&& input[d->i] != '|'
				&& input[d->i] != '<' && input[d->i] != '>')
				fill_word(input, d);
			if (d->len > 0)
				go_add_token(d->word, &d->len, tokens, d->quote);
		}
	}
	free(d->word);
	free(d);
}
