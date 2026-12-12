/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:52:05 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/26 00:16:39 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*build_heredoc_filename(int index, t_tok_info *info)
{
	char	*tmp_index;
	char	*tmp_path;

	tmp_index = ft_itoa(index, info->gc);
	tmp_path = join_g("/tmp/heredoc_", tmp_index, info->gc);
	return (join_g(tmp_path, ".txt", info->gc));
}

static int	try_open_unique_file(
	t_redirect *files, t_tok_info *info, char **filename_out)
{
	int		index;
	char	*filename;

	index = 0;
	while (1)
	{
		filename = build_heredoc_filename(index, info);
		files->fd = open(filename, O_EXCL | O_CREAT | O_RDONLY | O_TRUNC, 0644);
		if (files->fd >= 0)
		{
			*filename_out = filename;
			return (0);
		}
		if (access(filename, F_OK) != 0)
		{
			perror("open");
			return (-1);
		}
		index++;
		close(files->fd);
	}
}

int	open_unique_heredoc(t_redirect *files, t_tok_info *info)
{
	int		fd;
	char	*filename;

	filename = NULL;
	if (try_open_unique_file(files, info, &filename) == -1)
		return (-1);
	fd = open(filename, O_CREAT | O_WRONLY, 0644);
	if (fd < 0)
	{
		close(files->fd);
		perror("open");
		return (-1);
	}
	unlink(filename);
	return (fd);
}

int	open_heredoc(t_redirect *file)
{
	if (dup2(file->fd, STDIN_FILENO) == -1)
		return (perror("dup2"), 1);
	close(file->fd);
	return (0);
}
