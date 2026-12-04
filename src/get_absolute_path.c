/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_absolute_path.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkremnov <tkremnov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 16:40:40 by tkremnov          #+#    #+#             */
/*   Updated: 2025/03/03 13:40:52 by tkremnov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

static char	**extract_paths(char **envp)
{
	int	i;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (ft_split(envp[i] + 5, ':'));
		i++;
	}
	return (NULL);
}

static char	*get_valid_path(char *cmd, char **paths)
{
	char	full_path[PATH_MAX];
	int		i;
	char	*absolute_path;

	i = 0;
	while (paths[i])
	{
		ft_strlcpy(full_path, paths[i], PATH_MAX);
		ft_strlcat(full_path, "/", PATH_MAX);
		ft_strlcat(full_path, cmd, PATH_MAX);
		if (access(full_path, X_OK) == 0)
		{
			absolute_path = ft_strdup(full_path);
			return (absolute_path);
		}
		i++;
	}
	return (ft_strdup(cmd));
}

char	*get_absolute_path(char *cmd, char **envp)
{
	char	**paths;
	char	*absolute_path;

	if (!cmd || cmd[0] == '\0')
		exiterr(NULL);
	if (access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	paths = extract_paths(envp);
	if (!paths)
		return (NULL);
	absolute_path = get_valid_path(cmd, paths);
	free_arr(paths);
	return (absolute_path);
}
