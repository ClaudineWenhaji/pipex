/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clwenhaj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 18:23:31 by clwenhaj          #+#    #+#             */
/*   Updated: 2025/12/18 14:34:07 by clwenhaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	child2(int *fd, char **av, char **envp)
{
	int	outfile;

	outfile = open(av[4],
			O_WRONLY | O_CREAT | O_TRUNC,
			0644);
	if (outfile < 0)
		error_msg("Outfile");
	dup2(fd[0], STDIN_FILENO);
	dup2(outfile, STDOUT_FILENO);
	close(fd[0]);
	close(fd[1]);
	exec_cmd(av[3], envp);
}
