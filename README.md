# Linked lists

<div class="github-only">

[Read it online](https://elaborate-palmier-dba3e3.netlify.app/)

</div>

## Data structures

In programming, a data structure defines how a program handles a collection of data. 

It takes care of three things: 

- **storing** the data in memory
- **organising** it, by deciding where each element goes and how elements are connected to each other
- **managing** it, through functions that perform operations like finding, adding, deleting, and modifying elements

Some common examples: array, list, record (or tuple), hash table (or map), tree.

Most programming languages provide some ready-made data structures, but when they don't, we can always create our own.

C gives us only two basic, and very primitive, data structures:

- array: stores a series of elements of the same type
- struct: groups a few fields of different types into one record

## C arrays

Let's focus on the array first:

- its elements sit next to each other (contiguously) in memory
- we can navigate the array and reach each element through a pointer (or index)

```c
char    arr[5] = {'a', 'b', 'c', 'd', 'e'};
// access elements using an index
printf("%c\n", arr[0]);
printf("%c\n", arr[1]);
printf("%c\n", arr[2]);
// or through a pointer
char *ptr;
ptr = arr;
printf("%c\n", *ptr);
ptr++;
printf("%c\n", *ptr);
```

Full example: `examples/01_array_example.c`

![The array `arr`: indexes 0 to 4, addresses 0x100 to 0x104](images/array-example.png)

And that's it. There are no built-in operations: no pre-defined way of knowing its length or of adding/removing elements.

An array is also quite rigid: its size must be decided when it gets created and cannot (easily) be changed afterwards.

![Memory is one long row of bytes, shown here as a grid: the array takes 5 consecutive free cells](images/array-in-memory.png)

## Linked list to the rescue

A linked list is made of a series of nodes. The nodes can be stored anywhere in memory: two consecutive nodes can be in very different parts of memory. To connect them, each node has a pointer to the next node and in the last node that pointer is `NULL`.

![The same memory: the three nodes sit in scattered free cells, each pointing to the next](images/linked-list-in-memory.png)

Since a single node needs to store both some content and a pointer, we use a `struct` to define it.

```c
typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;
```


Let's go over the code above:

- `struct s_node`: creates a `struct` called `s_node`
    - the `s_` is required by the 42 Norm
- `typedef ... t_node`: creates an alias for the struct. With this we can declare a new node simply by writing `t_node my_node`
    - the `t_` prefix is also required by the 42 Norm
- `t_node` has two fields:
    - `char *content`: a string. To store any type of data, this could have been a `void *content`
    - `struct s_node *next`: a pointer to store the address of the next node in the list
        - IMPORTANT: inside the struct we can't use `t_node`, because the alias only exists once the compiler reaches `t_node`, at the end of the declaration

Here is the same list again, this time without the rest of the memory: each `next` stores the address of the following node. For simplicity, the drawing shows the strings inside the nodes, but `content` actually stores only their address.

![Three nodes linked together: each next field stores the address of the following node, the last one is NULL](images/linked-list-logic.png)

With that, we can define a new node like this:

```c
// define a new node
t_node	my_node;

// fill its fields
my_node.content = "first node";
my_node.next = NULL;
```

Full example: `examples/02_struct_node.c`

## Let's build a ToDo list

```c
#include <stdio.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

int	main(void)
{
	t_node	task1;
	t_node	task2;
	t_node	task3;

	task1.content = "buy food";
	task1.next = &task2;
	task2.content = "solve atoi";
	task2.next = &task3;
	task3.content = "study C";
	task3.next = NULL;
	printf("- %s\n", task1.content);
	printf("- %s\n", task2.content);
	printf("- %s\n", task3.content);
	return (0);
}
```

Full example: `examples/03_todo_list_stack.c`

Note: to keep the code simple, `content` points to string literals, which must not be modified. In a real program you would allocate a copy, for example with `ft_strdup`.

## Iterating a linked list

In the previous example we didn't use the `next` pointer yet, and even worse, we had to write a `printf` for each element.

Just like we loop over an array by incrementing an index, we loop over a list by following the `next` pointers.

The example below shows a new operator (`->`) that will be explained right after.

```c
#include <stdio.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

int	main(void)
{
	t_node	task1;
	t_node	task2;
	t_node	task3;
	// a pointer to save the start of the list
	t_node	*head;
	// a pointer we use to iterate the list
	t_node	*current;

	task1.content = "buy food";
	task1.next = &task2;
	task2.content = "solve atoi";
	task2.next = &task3;
	task3.content = "study C";
	task3.next = NULL;
	// head points to the first task
	head = &task1;
	// start from the head of the list
	current = head;
	while (current != NULL)
	{
		printf("- %s\n", current->content);
		current = current->next;
	}
	return (0);
}
```

Full example: `examples/04_iterating_list.c`

![head stays on the first node, while current moves from node to node until it becomes NULL](images/iterating-linked-list.png)

## Accessing struct fields

There are two ways of accessing fields in a `struct`:

- `.`: the dot, when we use a `struct` variable directly
- `->`: the arrow, when we use a `struct` through a pointer

A quick example:

```c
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
```

Full example: `examples/05_struct_fields.c`

## List on the heap

The main benefit of a linked list is that it can grow one node at a time, but to do so its nodes must first be created on the heap.

```c
#include <stdlib.h>

...

// this time tasks are pointers to t_node
t_node	*task1;
t_node	*task2;
t_node	*task3;

// we allocate a t_node on the heap for each task
task1 = malloc(sizeof(t_node));
task2 = malloc(sizeof(t_node));
task3 = malloc(sizeof(t_node));
if (task1 == NULL || task2 == NULL || task3 == NULL)
{
	free(task1);
	free(task2);
	free(task3);
	return (1);
}
// we use -> instead of .
task1->content = "buy food";
task2->content = "solve ft_split";
task3->content = "MORE C!";
// this time we don't need & to get the address of a t_node,
// since the task variables are already pointers
task1->next = task2;
task2->next = task3;
task3->next = NULL;
// let's free what we allocated
free(task1);
free(task2);
free(task3);
return (0);
```

Full example: `examples/06_list_on_heap.c` (it also prints the list)

## Add nodes dynamically

Even though we can create nodes on the heap, we're still creating them manually one by one.

Let's write two functions: 

- one that creates a new task
- and one that appends it to the list

### Create a new task

To create a new task (which is a node to be added to the list) we need a function that:

- takes a string as input
- declares a pointer to `t_node` and allocates memory for a new node on the heap
- makes its `content` point to the input string
- sets its `next` to `NULL`
- returns the new node (or `NULL` if `malloc` fails)

```c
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
```

### Append a task to the end of the list

Once we have a new task, we need to attach it to the list.

For that we need a function that:

- takes the head of the list and the new task
- walks through the list until it reaches the last node
- makes the `next` of the last node point to the new task

```c
void	ft_append_task(t_node *head, t_node *new_task)
{
	t_node	*last;

	last = head;
	while (last->next != NULL)
		last = last->next;
	last->next = new_task;
}
```

The loop is almost the same as the one we used to print the list, with one important difference in the condition:

- `current != NULL` stops *after* the last node, when there is nothing left to visit. That's what we want when we need to visit every node
- `last->next != NULL` stops *on* the last node, the only one whose `next` is `NULL`. That's what we want here, because we need to change its `next`

![Before: the list and the new node, still separate. After: the next of the last node now stores the address of the new node](images/appending-new-node.png)

This is the biggest difference compared to an array: to add an element, we only change one pointer. Nothing gets moved or copied, and we never run out of space, as long as `malloc` can find room for the new node.

While that's great, there's a disadvantage: to find the last node, we have to walk through the whole list every time. With a thousand tasks, that's a thousand steps for each new one.

Before moving on, let's look at three potential edge cases:

- what happens if there is only one task in the list?
- what happens if `new_task` is `NULL`?
- what happens if `head` is `NULL`?

The last one is a real problem: this function assumes that the list has at least one node. If `head` is `NULL`, there is no last node to attach the new task to: the new task should become the head itself. We'll see how to handle this in [Changing the head: pointers to pointers](#changing-the-head-pointers-to-pointers).

### Putting it all together

Now we can build the list with a few function calls, and print it with the same loop as before, moved into its own function:

```c
#include <stdio.h>
#include <stdlib.h>

// t_node, ft_create_task and ft_append_task as above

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
	t_node	*task1;
	t_node	*task2;
	t_node	*task3;

	task1 = ft_create_task("buy food");
	task2 = ft_create_task("study pointers (again)");
	task3 = ft_create_task("still more C");
	if (task1 == NULL || task2 == NULL || task3 == NULL)
	{
		free(task1);
		free(task2);
		free(task3);
		return (1);
	}
	head = task1;
	ft_append_task(head, task2);
	ft_append_task(head, task3);
	ft_print_tasks(head);
	free(task1);
	free(task2);
	free(task3);
	return (0);
}
```

Full example: `examples/07_append_task.c`

Creating and linking the tasks is now easy, but we still have to free every node by hand, one `free` for each task. With a longer list this quickly gets out of hand: we need a function that frees the whole list for us, which is what `ft_lstclear` does in Libft.

## Free the whole list

To free the whole list, we walk through it and free one node at a time. 

After `free(current)` the node doesn't exist anymore, so we can't read `current->next`: we have to save the address of the next node first, otherwise we lose the rest of the list.

```c
void	ft_free_list(t_node *head)
{
	t_node	*current;
	t_node	*temp;

	current = head;
	while (current != NULL)
	{
		temp = current->next;
		free(current);
		current = temp;
	}
}
```

The three `free` calls at the end of our `main` become a single `ft_free_list(head);`, however long the list is.

There is still a problem: after the call, the `head` variable in `main` still holds the address of the first node, which has been freed. If we use `head` again, for example to print the list, we read memory that doesn't belong to us anymore. A pointer like this is called a *dangling pointer*.

## Changing the head: pointers to pointers

We now have two open problems:

- `ft_append_task` crashes when the list is empty: in that case, the new task should become the head
- after `ft_free_list`, `head` still points to freed memory: it should become `NULL`

In both cases, the function needs to change the `head` variable of `main`. But a function only receives copies of its arguments.

It's the same with an `int`:

```c
void	set_zero(int n)
{
	n = 0;
}
```

Calling `set_zero(x)` wouldn't change `x`, because `n` is only a copy of it. To change `x`, the function needs its address:

```c
void	set_zero(int *n)
{
	*n = 0;
}
```

and we call it with `set_zero(&x)`.

`head` is a variable just like `x`: its value is an address instead of a number. When we pass `head` to a function, the function gets a copy of that address. The copy is enough to change the nodes, because it leads to the same nodes in memory, but not to change `head` itself. To do that, the function needs the address of `head`: `&head`, which is of type `t_node **`.

Inside a function that receives `t_node **head`:

- `head` (`t_node **`): the address of the caller's `head` variable, what the caller passes as `&head`
- `*head` (`t_node *`): the caller's `head` variable itself, which holds the address of the first node (or `NULL` if the list is empty). Assigning to `*head` changes the caller's `head`
- `**head` (`t_node`): the first node itself

### Append with a double pointer

If the list is empty, the new task becomes the head. The function also does nothing if it receives `NULL` pointers:

```c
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
```

Now we can start from an empty list:

```c
t_node	*head;

head = NULL;
ft_append_task(&head, ft_create_task("buy food"));
ft_append_task(&head, ft_create_task("solve libft"));
```

### Free with a double pointer

The loop is the same as before. At the end, the function sets the caller's `head` to `NULL`, so it can't be used by mistake:

```c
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
```

We call it with `ft_free_list(&head);`, and after the call `head` is `NULL`.

Full example: `examples/08_double_pointer.c`

## The final program

The `todo` folder puts everything together in a small program. It reads the tasks from the command line, appends them to a list that starts empty, prints them and frees the list:

- `todo.h`: the `t_node` struct and the function prototypes
- `list.c`: `ft_create_task`, and the double pointer versions of `ft_append_task` and `ft_free_list`
- `main.c`: `ft_print_tasks` and `main`

```
$ make
$ ./todo "buy food" "solve libft" "study C"
My tasks:
- buy food
- solve libft
- study C
```
