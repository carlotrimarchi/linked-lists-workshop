#include <stdlib.h>
#include "todo.h"

t_node	*ft_create_task(char *str)
{
	t_node	*task;

	task = malloc(sizeof(t_node));
	if (task == NULL)
		return (NULL);
	task->content = str;
	task->next = NULL;
	return (task);
}

void	ft_append_task(t_node **head, t_node *new_task)
{
	t_node	*last;

	if (head == NULL || new_task == NULL)
		return ;
	if (*head == NULL)
	{
		*head = new_task;
		return ;
	}
	last = *head;
	while (last->next != NULL)
		last = last->next;
	last->next = new_task;
}

void	ft_free_list(t_node **head)
{
	t_node	*current;
	t_node	*temp;

	if (head == NULL)
		return ;
	current = *head;
	while (current != NULL)
	{
		temp = current->next;
		free(current);
		current = temp;
	}
	*head = NULL;
}
