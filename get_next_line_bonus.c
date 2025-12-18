/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ckenaip <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/17 11:58:57 by ckenaip           #+#    #+#             */
/*   Updated: 2023/11/24 15:05:54 by ckenaip          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

/* Cette fonction doit lire ligne par ligne
 * Return la ligne lu
 * Return Null si 
 * 	plus de ligne a lire
 * 	une erreur apparait
 * Et continu de ligne en ligne apres indication, jusqu'a la fin
 */

/* READ (ssize_t read(int fd, void *buf, size_t count);)
 * renvoie -1 s'il echoue, sinon le nombre d'octects lu
 */

ssize_t	ft_strlen(char *str)
{
	ssize_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

// Verifie la presence de \n in slash ET si bytes_read == 0
// 74 = \n

int	found_newline(char *tab, ssize_t bytes_read)
{
	int	i;

	i = 0;
	if (bytes_read <= 0)
		return (1);
	if (!tab)
		return (0);
	while (tab[i])
	{
		if (tab[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

// Transfere tout le buffer dans stash

char	*buf_to_stash(char *buf, char *stash, ssize_t bytes_read)
{
	ssize_t	i;
	ssize_t	y;

	i = 0;
	y = 0;
	if (!stash)
	{
		stash = (char *)malloc(sizeof(char) * (bytes_read + 1));
		if (!stash)
			return (NULL);
		stash[bytes_read] = '\0';
	}
	else
	{
		y = ft_strlen(stash);
		stash = ft_realloc(stash, bytes_read + y + 1);
	}
	while (i < bytes_read)
	{
		stash[y + i] = buf[i];
		i++;
	}
	stash[y + i] = '\0';
	return (stash);
}

// Clear stash, malloc line, return line

char	*ft_line(char *line, char *stash)
{
	ssize_t	i;
	ssize_t	y;
	ssize_t	len;

	if (!stash || ft_strlen(stash) == 0)
		return (NULL);
	i = 0;
	len = ft_nstrlen(stash);
	line = (char *)malloc(sizeof(char) * len + 1);
	if (!line)
		return (NULL);
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	y = 0;
	while (stash[i + y])
	{
		stash[y] = stash[i + y];
		y++;
	}
	stash[y] = '\0';
	return (line);
}

char	*get_next_line(int fd)
{
	void		*buffer[BUFFER_SIZE];
	char		*line;
	ssize_t		bytes_read;
	static char	*stash[1024];

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, buffer, 0) < 0)
		return (NULL);
	line = NULL;
	bytes_read = 1;
	while (!found_newline(stash[fd], bytes_read))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read)
			stash[fd] = buf_to_stash((char *)buffer, stash[fd], bytes_read);
	}
	line = ft_line(line, stash[fd]);
	if (!line)
		free(stash[fd]);
	return (line);
}

/*int	main(void)
{
	int		fd0;
	int		fd1;
	int		fd2;
	int		i;
	char	*line;

	i = 0;
	line = NULL;
	fd0 = open("text.log", O_RDWR);
	fd1 = open("alter_line_nl", O_RDWR);
	fd2 = open("text2.log", O_RDWR);
	while (i < 7)
	{
		line = get_next_line(fd0);
		printf("line = %s\n", line);
		free(line);
		line = get_next_line(fd1);
		printf("line = %s\n", line);
		free(line);
		line = get_next_line(fd2);
		printf("line = %s\n", line);
		free(line);
		i++;
	}
	close(fd0);
	close(fd1);
	close(fd2);
	return (0);
}*/
