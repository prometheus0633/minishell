/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:21:56 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 22:41:57 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_main(t_main *main, char **env)
{
	t_env	*node;

	main->size = 0;
	node = cpy_env_vars(env);
	increase_shell_lvl(node);
	sig_handler();
	main->vars.env = node;
	main->new_input = NULL;
}

static int	init_main_2(t_main *main)
{
	set_readline(1, SET);
	main->input = readline(get_prompt());
	set_readline(0, SET);
	if (!main->input)
	{
		write(2, "exit\n", 6);
		free_env(main->vars.env);
		exit(set_exit_stauts(0, GET));
	}
	if (!ft_strcmp("", main->input))
	{
		free(main->input);
		return (-1);
	}
	return (0);
}

static int	init_main_3(t_main *main)
{
	int	flag;

	flag = 0;
	while (if_last_pipe(main->input))
	{
		main->new_input = readline("> ");
		if (!main->new_input)
		{
			error_cmd("syntax error : unexpected end of file\n", 258);
			flag = 1;
			break ;
		}
		main->input = ft_strjoin(main->input, " ");
		main->input = ft_strjoin(main->input, main->new_input);
		free(main->new_input);
	}
	add_history(main->input);
	if (flag)
	{
		free(main->input);
		return (-1);
	}
	return (0);
}

int	init_main_4(t_main *main)
{
	int	i;

	if (main->size == -1)
	{
		write(2, "syntax error.\n", 14);
		free(main->input);
		set_exit_stauts(258, SET);
		return (-1);
	}
	main->tokens = (t_token **)malloc(sizeof(t_token *) * (main->size + 1));
	tokenizer(main->input, main->tokens);
	expander(&main->tokens, main->vars.env);
	main->vars.cmds = extract(main->tokens, main->vars.env);
	i = 0;
	while (main->vars.cmds[i])
		skip_empty_and_vars(main->vars.cmds[i++]);
	main->vars.main = main;
	exec(&main->vars);
	free(main->input);
	free_tokens(main->tokens);
	free_cmds(main->vars.cmds);
	return (0);
}

int	main(int ac, char **av, char **env)
{
	t_main	main;

	((void)ac, (void)av);
	init_main(&main, env);
	while (1)
	{
		if (init_main_2(&main) == -1)
			continue ;
		if (init_main_3(&main) == -1)
			continue ;
		main.size = word_counter(main.input);
		if (init_main_4(&main) == -1)
			continue ;
	}
	free_env(main.vars.env);
	return (0);
}
