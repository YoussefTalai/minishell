/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   willdcard_tools.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:00:49 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 08:11:30 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_array(char **arr)
{
	int	i;

	i = 0;
	while (arr && arr[i])
		i++;
	return (i);
}

char	**ft_arrjoin(char **a1, char **a2, t_tok_info *info)
{
	int		len1;
	int		len2;
	char	**res;
	int		i;
	int		j;

	len1 = count_array(a1);
	len2 = count_array(a2);
	res = gc_malloc(sizeof(char *) * (len1 + len2 + 1), info->gc);
	if (!res)
		return (NULL);
	i = 0;
	while (i < len1)
	{
		res[i] = gc_strdup(a1[i], info->gc);
		i++;
	}
	j = 0;
	while (j < len2)
		res[i++] = gc_strdup(a2[j++], info->gc);
	res[i] = NULL;
	return (res);
}

char	**join_string_array(char **arr, char *str, t_tok_info *info)
{
	int		len;
	char	**res;
	int		i;

	len = count_array(arr);
	res = gc_malloc(sizeof(char *) * (len + 2), info->gc);
	if (!res)
		return (NULL);
	i = 0;
	while (i < len)
	{
		res[i] = gc_strdup(arr[i], info->gc);
		i++;
	}
	res[len] = gc_strdup(str, info->gc);
	res[len + 1] = NULL;
	return (res);
}
