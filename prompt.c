/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 18:44:11 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 22:44:54 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_parse_error(t_tok_info *info)
{
	if (!info || info->len_herdoc > 16)
	{
		if (info && info->len_herdoc > 16)
		{
			write(2, "Minishell: maximum here-document count exceeded", 44);
			exit(2);
		}
		return (1);
	}
	return (0);
}

static int	handle_heredoc_result(int res, t_tree *tree)
{
	if (res != 0)
		close_all_redirect_fds(tree);
	if (res == -1)
	{
		perror("fork failed");
		return (1);
	}
	else if (res == 1)
	{
		write(1, "\n", 1);
		return (1);
	}
	return (0);
}

static int	handle_fork_limit(t_tok_info *info)
{
	int	fork_num ;
	int	forks_avail;

	fork_num = count_fork_in_tree(info->tree, info);
	forks_avail = get_forkmax(*get_fork_number());
	if (forks_avail == -1)
	{
		ft_putstr_fd("minishell: fork: Resource temporarily unavailable\n", 2);
		update_status(1);
		return (1);
	}
	return (0);
}

int	handle_input(char *input, char **envp, t_env *my_env,
						struct termios *original)
{
	t_garbage	*gc;
	t_tok_info	*info;
	int			res;

	if (handle_null_input(input, envp))
		return (1);
	if (*input)
		add_history(input);
	gc = NULL;
	info = init_tok_info(&gc, input, my_env);
	info = parcing(info);
	if (handle_parse_error(info))
		return (gc_free_all(&gc), free(input), 0);
	res = run_heredoc_in_child(info, info->tree);
	if (res == 5)
		return (write(1, "\n", 1),
			tcsetattr(STDIN_FILENO, TCSANOW, original),
			update_status(1), gc_free_all(&gc), free(input), 0);
	if (handle_heredoc_result(res, info->tree))
		return (gc_free_all(&gc), free(input), 0);
	if (handle_fork_limit(info))
		return (gc_free_all(&gc), free(input), 0);
	execute_and_restore(info);
	tcsetattr(STDIN_FILENO, TCSANOW, original);
	return (gc_free_all(&gc), free(input), 0);
}

void	prompt(char **envp)
{
	char			*input;
	struct termios	original;
	t_env			*my_env;

	rl_catch_signals = 0;
	tcgetattr(STDIN_FILENO, &original);
	my_env = create_env(envp);
	while (1)
	{
		reset_flag();
		close_all();
		input = readline("MiniShell-$ ");
		if (handle_input(input, envp, my_env, &original))
			break ;
	}
	free_env(my_env);
}
