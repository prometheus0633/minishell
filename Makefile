Name = minishell
	
CC = cc

CFLAGS = -Wall -Wextra -Werror

SRC = envs_utils.c\
	get_envs.c\
	utils.c\
	utils_2.c\
	exit_status.c\
	utils_3.c\
	utils_4.c\
	tokenizer/word_counter.c\
	tokenizer/wc_utils.c\
	tokenizer/delimiter_part.c\
	tokenizer/tokenizer.c\
	tokenizer/tokenizer_utils.c\
	tokenizer/tokenizer_utils_2.c\
	expander/dollar_handler_utils.c\
	expander/dollar_handler.c\
	expander/expander_utils.c\
	expander/expander.c\
	expander/handle_quotes.c\
	extraction/extract.c\
	extraction/extract_utlis.c\
	extraction/tilde.c\
	extraction/allocate_files.c\
	extraction/files_utils.c\
	here_doc/here_doc.c\
	here_doc/here_doc_utils.c\
	here_doc/here_doc_expander.c\
	exec/builtins/build_echo.c\
	exec/builtins/utils.c\
	exec/builtins/build_env.c\
	exec/builtins/build_unset.c\
	exec/builtins/build_exit.c\
	exec/builtins/build_pwd.c\
	exec/builtins/build_export.c\
	exec/builtins/export_utils.c\
	exec/builtins/export_utils2.c\
	exec/builtins/build_cd.c\
	exec/builtins/cd_utils.c\
	exec/builtins/cd_utils_2.c\
	exec/files_management/open_files.c\
	exec/files_management/open_files_utils.c\
	exec/exec.c\
	exec/exec_utils.c\
	exec/parent_builtins.c\
	exec/child.c\
	exec/child_utils.c\
	signals.c\


		
OBJ = $(SRC:.c=.o)

MAIN = main.c

OBJ_MAIN = $(MAIN:.c=.o)

RM = rm -f

INC = minishell.h

LIBFT_PATH = libft

libft = $(LIBFT_PATH)/libft.a

all : $(libft) $(Name) 

$(libft) :
	make -C $(LIBFT_PATH)

$(Name) : $(OBJ_MAIN) $(OBJ) $(libft) $(INC)
	$(CC) $(CFLAGS) $(OBJ) $(OBJ_MAIN) $(libft) -o $(Name) -l readline
	$(RM) $(OBJ)  $(OBJ_MAIN)
	make -C $(LIBFT_PATH) clean

clean:
	$(RM) $(OBJ)  $(OBJ_MAIN)
	make -C $(LIBFT_PATH) clean
fclean: clean
	$(RM) $(Name_bonus) $(Name)
	make -C $(LIBFT_PATH) fclean

re : fclean all

.PHONY : all clean fclean re bonus

.SECONDARY : $(OBJ) $(OBJ_MAIN)
