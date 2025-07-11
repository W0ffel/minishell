/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 16:01:39 by jbaetsen          #+#    #+#             */
/*   Updated: 2025/07/11 11:33:08 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	concat_last_arg(t_mshell *shell, t_command *cmd, t_parser *p, char *content)
{
	char	*new_arg;

	new_arg = ft_strjoin_s(cmd->args[p->last_arg], content, shell, MEM_TEMP);
	if (!new_arg)
		return (0);
	cmd->args[p->last_arg] = new_arg;
	p->last_arg = count_args(cmd->args) - 1;
	return (1);
}

int	add_new_arg(t_mshell *shell, t_command *cmd, t_parser *p, char *content)
{
	int	result;

	result = add_arg_to_cmd(shell, cmd, content);
	if (result == 0)
		return (0);
	if (result == 2)
		return (1);
	p->last_arg = count_args(cmd->args) - 1;
	return (1);
}

int	handle_arg_logic(t_mshell *sh, t_parser *p, t_command *cmd, t_token *tok)
{
	char	*content;
	int		last_arg_valid;

	content = tok->content;
	last_arg_valid = (p->last_arg >= 0 && cmd->args && cmd->args[p->last_arg]);
	if (p->last_arg == 0 && tok->type == TOK_ENV_VAR)
		return (add_new_arg(sh, cmd, p, content));
	if (tok->space_before || (cmd->args && tok->type == TOK_ASSIGN)
		|| ft_strcmp(content, " ") == 0)
		return (add_new_arg(sh, cmd, p, content));
	if (tok->quote_id != -1 && tok->quote_id == p->last_quote_id)
		return (concat_last_arg(sh, cmd, p, content));
	if (tok->quote_id == -1 && !tok->space_before)
	{
		if (last_arg_valid)
			return (concat_last_arg(sh, cmd, p, content));
		return (add_new_arg(sh, cmd, p, content));
	}
	return (add_new_arg(sh, cmd, p, content));
}

int	add_or_concat_arg(t_mshell *shell, t_parser *p)
{
	t_command	*cmd;
	t_token		*tok;
	int			res;

	cmd = p->current_cmd;
	tok = p->current_token;
	if (!cmd || !tok)
		return (0);
	res = handle_arg_logic(shell, p, cmd, tok);
	if (res == 1 && tok->content && tok->content[0] != '\0')
		p->last_quote_id = tok->quote_id;
	return (res);
}
