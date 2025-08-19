/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bakarabu <bakarabu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 05:23:15 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/17 05:23:47 by bakarabu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_env(char **cmds, t_list *mini)
{
	int		i;
	char	*er;

	i = 0;
	if (cmds[1] != NULL)
	{
		er = cmds[1];
		printf("env: %s: No such file or directory\n", er);
		mini->exit_code = 1;
		return ;
	}
	while (mini->env[i])
	{
		if (ft_strchr(mini->env[i], '='))
			printf("%s\n", mini->env[i]);
		i++;
	}
}
