/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 05:26:18 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 05:37:05 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_exit_num(char *inp, int i, int len)
{
	char	*str_num;
	int		num;
	int		exit_code;

	str_num = ft_substr(inp, i, len);
	num = ft_atoi(str_num);
	free(str_num);
	if (num < 0)
		exit_code = (unsigned int)num;
	else
		exit_code = num;
	return (exit_code);
}

void	exit_with_num(char *inp, t_list *mini, t_cmd *cmd, t_token *tokens)
{
	int	len;
	int	i;
	int	exit_code;

	len = ft_strlen(inp);
	i = 5;
	printf("exit\n");
	while (inp[i])
	{
		if (!all_int(inp))
		{
			print_error(" numeric argument required\n");
			exit_frees(cmd, mini, tokens);
			free(inp);
			exit(2);
		}
		else
		{
			exit_code = get_exit_num(inp, i, len);
			exit_frees(cmd, mini, tokens);
			free(inp);
			exit(exit_code);
		}
		i++;
	}
}

int	exit_with_arg(char *inp, t_list *mini, t_cmd *cmd, t_token *tokens)
{
	char	**chk;
	char	*tmp;
	int		exit_code;

	exit_code = mini->exit_code;
	chk = ft_split(inp, ' ');
	tmp = quote_del(inp);
	if (ft_strncmp(tmp, "exit", 4) == 0 && (tmp[4] == '\0'))
	{
		free_db(chk);
		free(tmp);
		exit_frees(cmd, mini, tokens);
		exit(exit_code);
	}
	if (chk[1] && chk[2])
	{
		print_error("too many arguments\n");
		mini->exit_code = 1;
		free_db(chk);
		free (tmp);
		return (1);
	}
	free_db(chk);
	exit_with_num(tmp, mini, cmd, tokens);
	return (4);
}

int	ft_exit_chk(t_list *mini, char *input, t_cmd *cmd, t_token *tokens)
{
	int	exit_res;
	int	exit_int;

	exit_int = mini->exit_code;
	if ((ft_strncmp(input, "exit", 4) == 0)
		&& (input[4] == ' ' || input[4] == '\0'))
	{
		exit_res = exit_with_arg(input, mini, cmd, tokens);
		if (exit_res == 1)
			return (0);
		else
		{
			free_cmd_list(cmd);
			free_token_list(tokens);
			free_all(mini);
			free_db(mini->env);
			exit(exit_int);
		}
	}
	return (1);
}
