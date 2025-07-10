/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 13:09:41 by rmhazres          #+#    #+#             */
/*   Updated: 2025/07/10 11:37:02 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*generate_heredoc_file(int index, t_mshell *shell)
{
	char	*base;
	char	*suffix;
	char	*full;

	base = ft_strdup_s(shell, ".heredoc_temp", MEM_TEMP);
	if (!base)
		return (NULL);
	suffix = ft_itoa_s(shell, index, MEM_TEMP);
	if (!suffix)
		return (NULL);
	full = ft_strjoin_s(base, suffix, shell, MEM_TEMP);
	if (!full)
		return (NULL);
	return (full);
}

int	fork_heredoc(t_redir *redir, int index, t_mshell *shell)
{
	int		pid;
	int		status;
	char	*filename;

	filename = generate_heredoc_file(index, shell);
	if (!filename)
		return (perror("generate_heredoc_file"), EXIT_FAILURE);
	redir->file = filename;
	pid = fork();
	if (pid == -1)
		return (perror("fork"), EXIT_FAILURE);
	if (pid == 0)
		exit(handle_heredoc(redir, filename));
	waitpid(pid, &status, 0);
	if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
		return (EXIT_SUCCESS);
	if (WIFEXITED(status) && WEXITSTATUS(status) == 130)
	{
		shell->exit_status = 130;
		delete_all_heredoc_files(shell);
	}
	return (EXIT_FAILURE);
}

static int	check_line(char *line, t_redir *redir)
{
	if (!line)
	{
		ft_putstr_fd("warning: heredoc delimited by EOF (wanted `", 2);
		ft_putstr_fd(redir->delimiter, 2);
		ft_putstr_fd("`)\n", 2);
		free(line);
		return (0);
	}
	return (1);
}

int	handle_heredoc(t_redir *redir, const char *filename)
{
	int		fd;
	char	*line;

	signal(SIGINT, sigint_heredoc);
	signal(SIGQUIT, SIG_IGN);
	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (perror("heredoc open fails"), EXIT_FAILURE);
	while (1)
	{
		line = readline("Heredoc > ");
		if (!check_line(line, redir))
			break ;
		if (redir && ft_strcmp(line, redir->delimiter) == 0)
		{
			free(line);
			break ;
		}
		ft_putstr_fd(line, fd);
		ft_putstr_fd("\n", fd);
		free(line);
	}
	safe_close(&fd);
	return (0);
}
