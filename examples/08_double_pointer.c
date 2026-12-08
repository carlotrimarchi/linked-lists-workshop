#include <stdio.h>
#include <stdlib.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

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

void	ft_print_tasks(t_node *head)
{
	t_node	*current;

	current = head;
	while (current != NULL)
	{
		printf("- %s\n", current->content);
		current = current->next;
	}
}

int	main(void)
{
	t_node	*head;

	head = NULL;
	ft_append_task(&head, ft_create_task("buy food"));
	ft_append_task(&head, ft_create_task("solve libft"));
	ft_append_task(&head, ft_create_task("study C"));
	ft_print_tasks(head);
	ft_free_list(&head);
	return (0);
}
