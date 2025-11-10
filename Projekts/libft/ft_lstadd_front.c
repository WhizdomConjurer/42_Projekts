/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 19:01:22 by reriebsc          #+#    #+#             */
/*   Updated: 2025/03/14 09:47:44 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"
#include <stdlib.h>

// typedef struct		s_list
// {
// 	void			*content;
// 	struct s_list	*next;
// }					t_list;

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	*lst = new;
}

// t_list *ft_lstnew(void *content)
// {
// 	t_list	*newlist;

// 	newlist = malloc(sizeof(t_list));
// 	if (!newlist)
// 		return (NULL);
// 	newlist->content = content;
// 	newlist->next = NULL;
// 	return (newlist);
// }
// // Hilfsfunktion: Gibt die Liste aus
// void print_list(t_list *lst)
// {
// 	while (lst)
// 	{
// 		printf("%s -> ", (char *)lst->content);
// 		lst = lst->next;
// 	}
// 	printf("NULL\n");
// }

// // Testfunktion für `ft_lstadd_front`
// void test_ft_lstadd_front()
// {
// 	printf("🔹 Test: ft_lstadd_front\n");

// 	// Erstelle eine Liste mit zwei Elementen
// 	t_list *head = ft_lstnew("Zweites Element");
// 	t_list *first = ft_lstnew("Erstes Element");

// 	// Verbinde sie
// 	head->next = first;

// 	// Liste vor dem Hinzufügen ausgeben
// 	printf("Vorher: ");
// 	print_list(head);

// 	// Neues Element hinzufügen
// 	t_list *new_node = ft_lstnew("Neues Element");
// 	ft_lstadd_front(&head, new_node);

// 	// Liste nach dem Hinzufügen ausgeben
// 	printf("Nachher: ");
// 	print_list(head);

// 	// Speicher freigeben
// 	free(new_node);
// 	free(first);
// 	free(head);
// }

// int main()
// {
// 	test_ft_lstadd_front();
// 	return 0;
// }