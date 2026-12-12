/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_willdcards.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 08:12:57 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 08:25:23 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	match_pattern_s(char *pattern, char *filename)
{
	while (*pattern && *filename)
	{
		if (*pattern == '*')
		{
			pattern++;
			if (!*pattern)
				return (1);
			while (*filename)
			{
				if (match_pattern_s(pattern, filename))
					return (1);
				filename++;
			}
			return (0);
		}
		else if (*pattern == *filename)
			(1) && (pattern++, filename++);
		else
			return (0);
	}
	while (*pattern == '*')
		pattern++;
	return (*pattern == '\0' && *filename == '\0');
}

int	count_matching_files_s(char *pattern)
{
	DIR				*dir;
	struct dirent	*entry;
	int				count;

	dir = opendir(".");
	count = 0;
	if (!dir)
		return (0);
	entry = readdir(dir);
	while (entry)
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

char	**allocate_matches_s(char *pattern, t_tok_info *info, int *count)
{
	*count = count_matching_files_s(pattern);
	if (*count == 0)
		return (NULL);
	return (gc_malloc(sizeof(char *) * (*count + 1), info->gc));
}

void	fill_matches_s(char **matches, char *pattern, int count,
			t_tok_info *info)
{
	DIR				*dir;
	struct dirent	*entry;
	int				i;

	dir = opendir(".");
	i = 0;
	if (!dir)
		return ;
	entry = readdir(dir);
	while (entry && i < count)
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

char	**expand_wildcards_s(char *pattern, t_tok_info *info)
{
	int		count;
	char	**matches;

	matches = allocate_matches_s(pattern, info, &count);
	if (!matches)
		return (NULL);
	fill_matches_s(matches, pattern, count, info);
	return (matches);
}
