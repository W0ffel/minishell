/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 11:29:01 by rmhazres          #+#    #+#             */
/*   Updated: 2025/07/15 22:25:04 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_single_heredoc(t_redir *redir, int *index, t_mshell *shell)
{
	char	*filename;

	filename = generate_heredoc_file((*index)++, shell);
	if (!filename)
		return (perror("heredoc filename"), EXIT_FAILURE);
	redir->file = filename;
	if (fork_heredoc(redir, *index - 1, shell) != 0)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

int	prep_heredoc(t_mshell *shell)
{
	t_command	*cmd;
	t_redir		*redir;
	int			index;

	cmd = shell->commands;
	index = 0;
	while (cmd)
	{
		redir = cmd->infile;
		while (redir)
		{
			// if (redir->type == REDIR_HEREDOC) rami suspect this line for uninitialised values jump
				if (handle_single_heredoc(redir, &index, shell) != 0)
					return (EXIT_FAILURE);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (EXIT_SUCCESS);
}
