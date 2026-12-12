/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_willdcards.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 16:21:08 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 15:23:26 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	**allocate_matches(char *pattern, t_tok_info *info, int *count)
{
	*count = count_matching_files(pattern);
	if (*count == 0)
		return (NULL);
	return (gc_malloc(sizeof(char *) * (*count + 1), info->gc));
}

void	fill_matches(char **matches, char *pattern, int count, t_tok_info *info)
{
	DIR				*dir;
	struct dirent	*entry;
	int				i;

	dir = opendir(".");
	if (!dir)
		return ;
	i = 0;
	entry = readdir(dir);
	while (entry != NULL && i < count)
	{
		if (entry->d_name[0] == '.')
		{
			entry = readdir(dir);
			continue ;
		}
		if (match_pattern_s(pattern, entry->d_name))
			matches[i++] = gc_strdup(entry->d_name, info->gc);
		entry = readdir(dir);
	}
	matches[i] = NULL;
	closedir(dir);
}

char	**expand_wildcards(char *pattern, t_tok_info *info)
{
	int		count;
	char	**matches;

	matches = allocate_matches(pattern, info, &count);
	if (!matches)
		return (NULL);
	fill_matches(matches, pattern, count, info);
	return (matches);
}
