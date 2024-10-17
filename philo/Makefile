AR = ar -rcs

CC = cc

CFLAGS = -Wall -Wextra -Werror -I includes -pthread #-fsanitize=thread

NAME = philo

SRC =  sources/main.c\
		sources/atoi.c\
		sources/init.c\
		sources/utils.c\
		sources/method_utils.c\
		sources/method.c\
		sources/printf_philo.c\
		sources/philo_routine.c\

OBJS = $(SRC:.c=.o)

all : $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)
 
clean:
	rm -rf $(OBJS)

fclean : clean 
	rm -rf $(NAME)

re : fclean
	make all

.PHONY: all clean fclean re