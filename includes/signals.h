/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmhazres <rmhazres@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 12:52:59 by jbaetsen          #+#    #+#             */
/*   Updated: 2025/06/25 14:41:45 by rmhazres         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

// includes
# include <signal.h>
extern volatile sig_atomic_t g_exit_status;

//function prototypes
void	handle_sigint(int sig);
void	setup_signals(void);
void	sigint_heredoc(int sig);
void	setup_heredoc_signals(void);

#endif