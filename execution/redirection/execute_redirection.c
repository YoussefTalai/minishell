/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_redirection.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:50:41 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/27 10:08:12 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	execute_redirection(t_tok_info *info, t_tree *node)
{
	t_redirect	*curr;
	int			status;

	curr = node->files;
	while (curr)
	{
		status = handle_wildcard(curr, info);
		if (status != 0)
			return (1);
		status = handle_redirection_type(curr, info);
		if (status != 0)
			return (1);
		curr = curr->next;
	}
	return (0);
}

int	execute_redirection_in(t_redirect *file, t_tok_info *info)
{
	int	fd;

	if (!file->value || file->value[0] == '\0')
	{
		printf("Minishell: %s: ambiguous redirect\n", file->ambig);
		return (1);
	}
	fd = open(remove_marker(file->value, info), O_RDONLY);
	if (fd < 0)
		return (perror("open"), 1);
	if (dup2(fd, STDIN_FILENO) == -1)
		return (perror("dup2"), 1);
	close(fd);
	return (0);
}

int	execute_redirection_out(t_redirect *file, t_tok_info *info)
{
	int	fd;

	if (!file->value || file->value[0] == '\0')
	{
		printf("Minishell: %s: ambiguous redirect\n", file->ambig);
		return (1);
	}
	fd = open(remove_marker(file->value, info),
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("open");
		return (1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		perror("dup2 (redirect_out)");
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

int	execute_redirection_append(t_redirect *file, t_tok_info *info)
{
	int	fd;

	if (!file->value || file->value[0] == '\0')
	{
		printf("Minishell: %s: ambiguous redirect\n", file->ambig);
		return (1);
	}
	fd = open(remove_marker(file->value, info),
			O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd < 0)
	{
		perror("open");
		return (1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		perror("dup2 (redirect_append)");
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

int	execute_redirection_heredoc(t_tok_info *info, t_redirect *file, int fd)
{
	char	*line;
	char	*tmp;

	while (1)
	{
		line = readline("> ");
		if (!line || ft_strcmp(line, remove_marker(file->value, info)) == 0)
		{
			free(line);
			break ;
		}
		tmp = line;
		line = expand_heredoc(info, tmp, file);
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	return (0);
}
