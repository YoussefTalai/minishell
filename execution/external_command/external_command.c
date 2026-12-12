/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   external_command.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 13:51:58 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 22:28:59 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	handle_direct_path(t_tok_info *info, t_tree *node)
{
	struct stat	sb;

	if (!access(node->argument[0], F_OK)
		&& !(stat(node->argument[0], &sb) == 0 && S_ISDIR(sb.st_mode)))
	{
		info->env_s = env_list_to_array(info->env_l, info);
		return (run_command(node->argument[0],
				node->argument, info->env_s));
	}
	if (stat(node->argument[0], &sb) == 0 && S_ISDIR(sb.st_mode))
		return (write_error(node->argument[0],
				"is a directory"), 126);
	if (access(node->argument[0], F_OK) != 0)
	{
		if (errno == ENOENT)
			return (write_error(node->argument[0],
					"No such file or directory"), 127);
		else if (errno == ENOTDIR)
			return (write_error(node->argument[0],
					"Not a directory"), 126);
	}
	if (access(node->argument[0], X_OK) != 0)
		return (write_error(node->argument[0],
				"Permission denied"), 126);
	return (127);
}

static int	handle_search_path(t_tok_info *info,
				t_tree *node, char **str)
{
	struct stat		sb;
	char			*full_path;
	char			*join;

	full_path = check_path(str, node->argument[0], info);
	if (!str || !str[0])
	{
		if (stat(node->argument[0], &sb) == 0 && S_ISDIR(sb.st_mode))
			return (write_error(node->argument[0],
					"is a directory"), 126);
		join = join_g("./", node->argument[0], info->gc);
		if (!access(join, F_OK))
		{
			info->env_s = env_list_to_array(info->env_l, info);
			return (run_command(join, node->argument, info->env_s));
		}
		return (write_error(node->argument[0],
				"No such file or directory"), 127);
	}
	if (!full_path)
		return (write_error(node->argument[0],
				"command not found"), 127);
	info->env_s = env_list_to_array(info->env_l, info);
	return (run_command(full_path, node->argument, info->env_s));
}

int	execute_external(t_tok_info *info, t_tree *node)
{
	char	**str;

	str = get_path(info->env_l, info);
	if (sep_exist(node->argument[0], '/'))
		return (handle_direct_path(info, node));
	return (handle_search_path(info, node, str));
}

void	write_error(char *cmd, char *msg)
{
	write(2, "Minishell: ", 11);
	write(2, cmd, ft_strlen(cmd));
	write(2, ": ", 2);
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
}
