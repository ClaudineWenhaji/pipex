/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clwenhaj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 18:23:05 by clwenhaj          #+#    #+#             */
/*   Updated: 2025/12/18 14:33:36 by clwenhaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

// lit depuis un fichier d'entree
// ecrit dans un pipe
// et execute la premiere commande
//
// Equivalent shell: < infile cmd1 | cmd2 > outfile
// child1 s'occupe de: < infile cmd1
//
// fd: tableau de 2 int --> le pipe   fd[0]: lecture fd[1]: ecriture
// av: arguments
// envp: variables d'environnement (pour execve)

void	child1(int *fd, char **av, char **envp)
{
	int	infile;

	infile = open(av[1], O_RDONLY);
	if (infile < 0)
		error_msg("Infile");
	dup2(infile, STDIN_FILENO);
	dup2(fd[1], STDOUT_FILENO);
	close(fd[0]);
	close(fd[1]);
	exec_cmd(av[2], envp);
}
