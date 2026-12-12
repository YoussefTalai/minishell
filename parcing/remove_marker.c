/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_marker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 07:19:34 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/27 09:38:20 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_clean_len(char *s)
{
	int	len;
	int	i;

	len = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] != '\2')
			len++;
		i++;
	}
	return (len);
}

char	*remove_marker(char *s, t_tok_info *info)
{
	char	*clean;
	int		j;
	int		k;

	clean = gc_calloc(count_clean_len(s) + 1, sizeof(char), info->gc);
	j = 0;
	k = 0;
	while (s[j])
	{
		if (s[j] != '\2')
			clean[k++] = s[j];
		j++;
	}
	clean[k] = '\0';
	return (clean);
}

char	**clean_args(char **args, t_tok_info *info)
{
	int		i;
	char	**result;

	i = 0;
	while (args[i])
		i++;
	result = gc_calloc(i + 1, sizeof(char *), info->gc);
	i = 0;
	while (args[i])
	{
		result[i] = remove_marker(args[i], info);
		i++;
	}
	result[i] = NULL;
	return (result);
}
