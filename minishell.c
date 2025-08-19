/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadalici <hadalici@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 09:45:26 by bakarabu          #+#    #+#             */
/*   Updated: 2025/08/19 04:09:45 by hadalici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal = 0;

void	paths(char **env, t_list *mini)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (ft_strncmp("PATH=", env[i], 5) == 0)
			mini->path = ft_strdup(env[i] + 5);
		if (ft_strncmp("HOME=", env[i], 5) == 0)
			mini->home = ft_strdup(env[i] + 5);
		i++;
	}
	if (mini->path)
		mini->paths = ft_split(mini->path, ':');
}

void	minishell(t_list *mini, t_cmd *cmd, t_token *tokens)
{
	mini->input = readline("minishell$ ");
	if (!mini->input)
		eof_signal(cmd, mini, tokens);
	if (mini->input[0] == '\0' || !ft_exit_chk(mini, mini->input, cmd, tokens))
	{
		free(mini->input);
		mini->input = NULL;
		return ;
	}
	add_history(mini->input);
	mini->command_c++;
	rl_on_new_line();
	ft_token(mini->input, &tokens, mini, mini->env);
	if (!syntax_chk(tokens, mini))
		return (err_free(mini, tokens), tokens = NULL, (void) NULL);
	cmd = ft_parsing(tokens, mini);
	if (cmd == NULL)
	{
		err_free(mini, tokens);
		return (free_db(mini->env), mini->env = NULL, (void) NULL);
	}
	free_token_list(tokens);
	free_for_signal(mini, cmd, NULL);
	executer(mini, cmd, 0);
	free_after_exe(mini, tokens, cmd);
}

int	main(int ac, char **av, char **env)
{
	t_list	*mini;
	t_token	*tokens;
	t_cmd	*cmd;

	(void)ac;
	(void)av;
	tokens = NULL;
	cmd = NULL;
	mini = malloc(sizeof(t_list));
	if (!mini)
		return (0);
	ft_memset(mini, 0, sizeof(t_list));
	mini->env = copy_env(env);
	free_mainp_signal(mini);
	while (1)
	{
		signal(SIGINT, handle_sig);
		signal(SIGQUIT, SIG_IGN);
		minishell(mini, cmd, tokens);
	}
	return (0);
}
