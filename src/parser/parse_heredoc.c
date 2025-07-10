/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_heredoc.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 11:17:42 by rmhazres          #+#    #+#             */
/*   Updated: 2025/07/10 11:21:10 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_redir	*set_delim(t_mshell *shell, t_token *token)
{
	t_redir	*node;

	node = ft_malloc_s(shell, sizeof(t_redir), MEM_TEMP);
	if (!node)
		return (NULL);
	node->type = REDIR_HEREDOC;
	node->delimiter = ft_strdup_s(shell, token->content, MEM_TEMP);
	if (!node->delimiter)
		return (NULL);
	node->file = NULL;
	node->append = false;
	node->next = NULL;
	return (node);
}

static void	append_infile_redir(t_command *cmd, t_redir *node)
{
	t_redir	*cur;

	if (!cmd->infile)
		cmd->infile = node;
	else
	{
		cur = cmd->infile;
		while (cur->next)
			cur = cur->next;
		cur->next = node;
	}
}

t_parser_state	parse_heredoc(t_mshell *shell, t_parser *p)
{
	t_token	*current;
	t_redir	*node;

	if (!p->current_cmd)
	{
		p->current_cmd = init_command(shell, p);
		if (!p->current_cmd)
			return (PARSE_ERROR);
	}
	current = p->current_token;
	if (!current || (current->type != TOK_WORD && current->type != TOK_QUOTED))
		return (PARSE_ERROR);
	node = set_delim(shell, current);
	if (!node)
		return (PARSE_APPEND);
	append_infile_redir(p->current_cmd, node);
	return (PARSE_DEFAULT);
}
