#include <stdio.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

int	main(void)
{
	// declare a variable of type t_node
	t_node	task;
	// declare a pointer to a t_node
	t_node	*ptr;

	// make ptr point to task
	ptr = &task;
	// modify the content directly using .
	task.content = "solve atoi";
	// print the content using .
	printf("%s\n", task.content);
	// modify the content through the pointer using ->
	ptr->content = "solve putnbr";
	// print the content through the pointer using ->
	printf("%s\n", ptr->content);
	// the arrow is just a shorthand for this
	printf("%s\n", (*ptr).content);
	// let's verify that this actually worked
	printf("%s\n", task.content);
	return (0);
}
