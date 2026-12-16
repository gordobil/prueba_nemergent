
NAME		=	exec
CC			=	gcc
SOURCES		=	main.c \
				list.c \
				thread.c
OBJECTS		=	$(SOURCES:.c=.o)
INCLUDE		=	list.h \
				thread.h

all:			$(NAME)
.SILENT:
$(NAME):		$(OBJECTS) $(INCLUDE)
				@$(CC) $(OBJECTS) -o $(NAME)
				@mkdir ./objects/
				@mv $(OBJECTS) ./objects/
				@echo " ¬ Compilation complete."

clean:
				@rm -rf ./objects/
				@rm -f *.o
				@echo " ¬ Objects removed."

fclean:			clean
				@rm -f $(NAME)
				@echo " ¬ Executable removed."

re:				fclean all

.PHONY:			all clean fclean re
