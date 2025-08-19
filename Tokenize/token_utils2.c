/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 07:32:52 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 04:53:55 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	single_qoute(char *input, t_token_data *d)
{
	d->quote = 1;
	d->i++;
	while (input[d->i] && input[d->i] != '\'' && input[d->i] != '\\')
	{
		d->word[d->len++] = input[d->i++];
	}
	if (input[d->i] == '\'')
		d->i++;
}

static void	double_quote(char *input, t_token_data *d)
{
	d->quote = 2;
	d->i++;
	while (input[d->i] && input[d->i] != '"')
	{
		d->word[d->len++] = input[d->i++];
	}
	if (input[d->i] == '"')
		d->i++;
}

void	quotes_direc(char *input, t_token_data *d)
{
	if (input[d->i] == '\'')
		single_qoute(input, d);
	else
		double_quote(input, d);
}
