/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clwenhaj <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 15:08:48 by clwenhaj          #+#    #+#             */
/*   Updated: 2025/12/18 14:14:20 by clwenhaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	free_all(char *p, char **tab)
{
	free(p);
	free_tab(tab);
}

void	exec_cmd(char *cmd, char **envp)
{
	char	**args;
	char	*path;

	args = ft_split(cmd, ' ');
	if (!args || !args[0])
		error_msg("Wrong Command");
	path = find_path(args[0], envp);
	if (!path)
	{
		free_tab(args);
		error_msg("No Command in Path");
	}
	if (execve(path, args, envp) == -1)
	{
		free_all(path, args);
		error_msg("Error: Execve");
	}
}
