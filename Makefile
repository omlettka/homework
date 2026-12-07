NAME := sort

all:
	mkdir -p $(NAME)/src $(NAME)/build $(NAME)/includes
	@printf "CC := gcc\nNAME := %s\nall:\n\t\$$(CC) src/*.c -o build/\$$(NAME)\nclean:\n\trm -f build/\$$(NAME)\n" "$(NAME)" > $(NAME)/Makefile


clean:
	rm -rf $(NAME)