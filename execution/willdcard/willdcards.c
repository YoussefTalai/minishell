/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   willdcards.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:31:45 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 15:24:10 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	if_doubl_single(char *arg)
{
	int	i;

	i = 0;
	while (arg[i])
	{
		if (arg[i] == '*' && i > 0 && arg[i - 1] == '\2' && arg[i + 1] == '\2')
			return (99999);
		i++;
	}
	return (11111);
}

char	**expand_arguments(char **args, t_tok_info *info)
{
	char	**new_args;
	char	**expanded;
	int		i;

	new_args = NULL;
	i = 0;
	while (args && args[i])
	{
		if (if_doubl_single(args[i]) == 99999)
		{
			new_args = join_string_array(new_args, args[i], info);
		}
		else if (ft_strchr(args[i], '*'))
		{
			expanded = expand_wildcards(args[i], info);
			if (expanded && expanded[0])
				new_args = ft_arrjoin(new_args, expanded, info);
			else
				new_args = join_string_array(new_args, args[i], info);
		}
		else
			new_args = join_string_array(new_args, args[i], info);
		i++;
	}
	return (new_args);
}

int	count_matching_files(char *pattern)
{
	DIR				*dir;
	struct dirent	*entry;
	int				count;

	dir = opendir(".");
	if (!dir)
		return (0);
	count = 0;
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] == '.')
		{
			entry = readdir(dir);
			continue ;
		}
		if (match_pattern_s(pattern, entry->d_name))
			count++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (count);
}
