/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 00:16:44 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/26 18:51:43 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putstr_fd(char *s, int fd)
{
	if (!s || fd < 0)
		return ;
	write(fd, s, ft_strlen(s));
}

void	ft_putstr_fd_value(char *s, int fd, int flag)
{
	if (!s || fd < 0)
		return ;
	if (flag)
	{
		write(2, "`", 1);
		write(fd, s, ft_strlen(s));
		write(2, "`\n", 3);
	}
	else
	{
		write(2, "`", 1);
		write(2, "\n", 3);
	}
}
