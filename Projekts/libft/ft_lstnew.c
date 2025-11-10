/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 18:53:56 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/14 09:47:58 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

// typedef struct		s_list
// {
// 	void			*content;
// 	struct s_list	*next;
// }					t_list;

t_list	*ft_lstnew(void *content)
{
	t_list	*newlist;

	newlist = malloc(sizeof(t_list));
	if (!newlist)
		return (NULL);
	newlist->content = content;
	newlist->next = NULL;
	return (newlist);
}

// #include <stdio.h>
// int main(void)
// {
// 	// Test-Content
// 	char *content = "Hello, world!";

// 	// Erstelle ein neues Listenelement
// 	t_list *node = ft_lstnew(content);

// 	// Teste, ob das Element korrekt erstellt wurde
// 	if (node == NULL)
// 	{
// 		printf("Fehler: Konnte Listenelement nicht erstellen.\n");
// 		return (1);
// 	}

// 	// Gebe die Werte des Listenelements aus
// 	printf("Content: %s\n", (char *)node->content);
// 	printf("Next: %p\n", (void *)node->next);

// 	// Speicher freigeben
// 	free(node);

// 	return 0;
// }