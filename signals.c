/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 17:39:51 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/28 18:54:23 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	disable_echoctl(void)
{
	struct termios	term;

	tcgetattr(STDIN_FILENO, &term);
	term.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

static void	ctl_c(int sig)
{
	if (sig == SIGINT)
	{
		if (set_readline(0, GET) == 1)
		{
			set_exit_stauts(1, SET);
			write(1, "\n", 1);
			rl_replace_line("", 0);
			rl_on_new_line();
			rl_redisplay();
		}
		else if (set_child(0, GET))
			write(1, "\n", 1);
	}
}

void	sig_quit(int sig)
{
	(void)sig;
	if (set_herdoc(0, GET))
		return ;
	else if (set_child(0, GET))
	{
		write(1, "Quit: \n", 8);
	}
	else
	{
		write(1, "  \b\b", 4);
		rl_on_new_line();
		rl_redisplay();
	}
}

void	sig_handler(void)
{
	disable_echoctl();
	signal(SIGINT, ctl_c);
	signal(SIGQUIT, sig_quit);
}
