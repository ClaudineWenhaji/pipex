/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clwenhaj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 15:10:05 by clwenhaj          #+#    #+#             */
/*   Updated: 2025/12/18 14:36:44 by clwenhaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int ac, char **av, char **envp)
{
	int		fd[2];
	pid_t	p1;
	pid_t	p2;

	if (ac != 5)
		error_msg("Error in Arguments");
	if (pipe(fd) == -1)
		error_msg("Error in Pipe");
	p1 = fork();
	if (p1 < 0)
		error_msg("Error in Fork1");
	if (p1 == 0)
		child1(fd, av, envp);
	p2 = fork();
	if (p2 < 0)
		error_msg("Error in Fork2");
	if (p2 == 0)
		child2(fd, av, envp);
	close(fd[0]);
	close(fd[1]);
	waitpid(p1, NULL, 0);
	waitpid(p2, NULL, 0);
	return (0);
}
