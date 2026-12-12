NAME = minishell
CC = cc 
CFLAGS = -Wall -Wextra -Werror
PARS = parcing
EX = execution
EXE = execution/enverment
LIB = libft

SOURCES = minishell.c input.c prompt.c\
	$(LIB)/ft_substr.c $(LIB)/ft_strlen.c $(LIB)/ft_strncmp.c $(LIB)/ft_strndup.c \
	$(LIB)/ft_isalnum.c $(LIB)/ft_memcpy.c $(LIB)/ft_isalpha.c $(LIB)/ft_isdigit.c $(LIB)/ft_strcmp.c \
	$(LIB)/ft_strchr.c $(LIB)/ft_strdup.c $(LIB)/ft_strjoin.c $(LIB)/ft_strnstr.c $(LIB)/ft_tolower.c \
	$(LIB)/gc_split.c $(LIB)/gc_substr.c $(LIB)/ft_itoa.c $(LIB)/ft_putstr_fd.c $(LIB)/ft_strcpy.c  $(LIB)/ft_bzero.c\
	\
	$(PARS)/build_ast_redirect.c $(PARS)/build_ast.c $(PARS)/expand_str.c $(PARS)/var_expand.c $(PARS)/expanding.c $(PARS)/export_args.c \
	$(PARS)/ft_str_join_garbage.c $(PARS)/gc_malloc.c $(PARS)/gc_split_export.c $(PARS)/node_command.c $(PARS)/remove_marker.c\
	$(PARS)/parce_input.c $(PARS)/add_new_tool.c $(PARS)/tools.c $(PARS)/simple_cmd.c $(PARS)/reduction.c $(PARS)/remove_qoutes.c $(PARS)/replace_quote.c $(PARS)/syntax_error.c $(PARS)/tokenazation.c \
	\
	$(EX)/builtings/cd.c $(EX)/enverment/create_env.c $(EX)/builtings/env.c $(EX)/builtings/pwd.c $(EX)/builtings/tools.c $(EX)/execute_tree.c $(EX)/external_command/excute_command.c\
	$(EX)/builtings/echo.c $(EX)/builtings/export.c $(EX)/builtings/ft_export.c $(EX)/builtings/exit.c $(EX)/builtings/unset.c $(EX)/external_command/tools.c\
	$(EX)/execute_pipe.c $(EX)/redirection/execute_redirection.c $(EX)/update_status.c $(EXE)/env_normal.c $(EXE)/env_minimal.c $(EXE)/free_enverment.c \
	$(EX)/static_variable/update_pwd_cpy.c $(EX)/redirection/heredoc.c $(EX)/static_variable/get_heredoc_fd.c\
	$(EX)/willdcard/willdcards.c $(EX)/willdcard/willdcard_tools.c $(EX)/builtings/tools2.c $(EX)/builtings/cd_tools.c\
	$(EX)/external_command/tools2.c $(EX)/builtings/execute_builtings.c $(EX)/external_command/external_command.c \
	$(EX)/redirection/run_heredoc_child.c $(EX)/willdcard/expand_willdcards.c $(EX)/static_variable/update_flag.c $(EX)/external_command/run_command.c \
	$(EX)/redirection/handel_signel_heredoc.c $(EX)/willdcard/redirection_willdcards.c $(EX)/redirection/tools.c \
	$(EX)/static_variable/export_flag.c \

OBJECTS = $(SOURCES:.c=.o)

READLINE_COMPILE = -I$(shell brew --prefix readline)/include
READLINE_LINK = -lreadline -L$(shell brew --prefix readline)/lib

all: $(NAME)

$(NAME): $(OBJECTS)
	@$(CC) $(CFLAGS) $(OBJECTS) -o $(NAME) $(READLINE_LINK)
	@echo "                                                                                             "
	@echo "                                                                                             "
	@echo "  ░███     ░███░██████░███    ░██░██████░██████  ░██     ░██░██████████░██        ░██        " 
	@echo "  ░████   ░████  ░██  ░████   ░██  ░██ ░██   ░██ ░██     ░██░██        ░██        ░██        "
	@echo "  ░██░██ ░██░██  ░██  ░██░██  ░██  ░██░██        ░██     ░██░██        ░██        ░██        "
	@echo "  ░██ ░████ ░██  ░██  ░██ ░██ ░██  ░██ ░████████ ░██████████░█████████ ░██        ░██        "
	@echo "  ░██  ░██  ░██  ░██  ░██  ░██░██  ░██        ░██░██     ░██░██        ░██        ░██        "
	@echo "  ░██       ░██  ░██  ░██   ░████  ░██ ░██   ░██ ░██     ░██░██        ░██        ░██        "
	@echo "  ░██       ░██░██████░██    ░███░██████░██████  ░██     ░██░██████████░██████████░██████████"
	@echo "                                                                                             "
	@echo "                             💻  Minishell_Ytalai_Bchafi  💻 						        "
	@echo "                                                                                             "
	@echo "                                                                                             "

%.o: %.c minishell.h
	@$(CC) $(CFLAGS) $(READLINE_COMPILE) -c $< -o $@

clean:
	@rm -rf $(OBJECTS)
	@echo "##<<  The Clean Is Done  >>##"

fclean: clean
	@rm -rf $(NAME)
	@echo "##<<  The Full Clean Is Done  >>##"

re: fclean all
