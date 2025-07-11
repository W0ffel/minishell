/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 19:08:53 by jbaetsen          #+#    #+#             */
/*   Updated: 2025/07/11 17:01:39 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

t_lexstate	handle_char(t_mshell *shell, t_lexer *l, char c)
{
	//printf("the state is %u and the char is %c \n", l->state, c);
	if (l->state == LEXER_DEFAULT)
		return (default_state(shell, l, c));
	else if (l->state == LEXER_ASSIGN)
		return (assign_state(shell, l, c));
	else if (l->state == LEXER_SQUOTE)
		return (s_quote_state(shell, l, c));
	else if (l->state == LEXER_DQUOTE)
		return (d_quote_state(shell, l, c));
	else if (l->state == LEXER_ENV || l->state == LEXER_QUOTED_ENV)
		return (env_state(shell, l, c));
	else if (l->state == LEXER_REDIR_IN || l->state == LEXER_REDIR_OUT)
		return (redir_state(shell, l, c));
	return (LEXER_ERROR);
}

void	init_lexer(t_mshell *shell, t_lexer *l)
{
	ft_bzero(l, sizeof(t_lexer));
	l->input = shell->line;
	l->index = 0;
	l->state = LEXER_DEFAULT;
	l->buffer = NULL;
	l->tokens = NULL;
	l->current_quote_id = 0;
	l->in_dquote = false;
	l->space = false;
}

int	process_line_loop(t_mshell *shell, t_lexer *l)
{
	char	c;

	c = l->input[l->index];
	while (l->input[l->index])
	{
		c = l->input[l->index];
		//printf("first the state is %u and the char is %c \n", l->state, c);
		if (l->state)
		if ((c == ' ' || c == '\t') && !l->in_dquote
		&& (l->state == LEXER_DEFAULT))
		{
			printf("BAM the state is %u and the char is '%c' \n", l->state, c);
			if (l->buffer && *l->buffer)
				add_token(shell, l, find_token_type(l->buffer, l->state));
			l->state = LEXER_DEFAULT;
			l->space = true;
			l->index++;
			continue ;
		}
		// if (c == '$' && l->input[l->index + 1] &&  l->input[l->index + 1] == ' ')
		// 	l->state = LEXER_DEFAULT;
		// else 
			l->state = handle_char(shell, l, c);
		printf("first after the state is %u and the char is '%c' \n", l->state, c);
		if (l->state == LEXER_ERROR)
			return (0);
		l->index++;
	}
	return (1);
}

t_token	*lexer(t_mshell *shell)
{
	t_lexer	*l;

	if (!shell->line || *(shell->line) == '\0')
		return (NULL);
	l = ft_malloc_s(shell, sizeof(t_lexer), MEM_TEMP);
	if (!l)
		return (NULL);
	init_lexer(shell, l);
	if (!process_line_loop(shell, l))
		return (NULL);
	printf("lexer %u\n",l->state);
	printf("lexer inside  %s\n",l->buffer);
	if (!finalize_tokens(shell, l))
		return (NULL);
	if (!validate_tokens(l))
	{
		print_err("minishell", "syntax error: unexpected end after", "'|'");
		return (NULL);
	}
	return (l->tokens);
}
