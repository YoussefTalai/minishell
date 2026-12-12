/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 06:30:44 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 20:36:10 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <dirent.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <signal.h>
# include <unistd.h>
# include <string.h>
# include <limits.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "libft/libft.h"
# include <fcntl.h>
# include <termios.h>
# include <errno.h>
# include <sys/stat.h>

typedef enum type
{
	WORD,
	SINGLE_QUOTE,
	DOUBLE_QUOTE,
	REDIRECT_IN,
	REDIRECT_OUT,
	APPEND,
	HEREDOC,
	AND_IF,
	OR_IF,
	PIPE,
	LEFT_PAREN,
	RIGHT_PAREN,
	VARIABLE,
	STRING,
	GROUP,
	CMD,
	REDIR,
	BLOCK,
}	t_type;

typedef struct s_env
{
	char			*key;
	char			*value;
	int				flag;
	int				hiden;
	struct s_env	*next;
}	t_env;

typedef struct s_garbage
{
	void				*ptr;
	struct s_garbage	*next;
}	t_garbage;

typedef struct s_token
{
	char			*value;
	t_type			type;
	struct s_token	*prev;
	struct s_token	*next;
	int				index;
}	t_token;

typedef struct s_redirect
{
	t_type				type;
	char				*value;
	char				*ambig;
	int					here_qpute;
	int					index;
	int					word_len;
	int					fd;
	struct s_redirect	*next;
	t_token				*prev;
}	t_redirect;

typedef struct s_block
{
	t_type			type;
	int				start;
	int				end;
	t_token			*tokens_op;
	t_redirect		*token_red;
	struct s_block	*next;
}	t_block;

typedef struct s_tree_node
{
	t_type				type;
	char				**argument;
	t_redirect			*files;
	struct s_tree_node	*left;
	struct s_tree_node	*right;
	char				**r_cmd;
}	t_tree;

typedef struct s_tokenizer_info
{
	int			i;
	int			left_paren;
	int			s;
	char		*input;
	t_token		*tokens;
	t_garbage	**gc;
	t_env		*env_l;
	char		**env_s;
	t_block		*blocks;
	char		**cmd;
	t_tree		*tree;
	int			last_index;
	t_type		type_t;
	t_redirect	*token_redirect;
	int			lo_redir;
	int			var_start;
	int			v_ex_status;
	bool		ex_is_qoute;
	char		*key;
	char		*value;
	int			key_quote;
	int			in_export_quote;
	char		*expand;
	int			feq;
	int			here_qpute;
	int			len_expand;
	int			len_herdoc;
}	t_tok_info;

typedef struct s_stack_node
{
	t_token				*token;
	struct s_stack_node	*next;
}	t_stack;

char		*gc_substr(char const *s,
				unsigned int start, size_t len, t_garbage **gc);
void		*gc_malloc(size_t size, t_garbage **gc);
char		*gc_strdup(char *s, t_garbage **gc);
char		*gc_strndup(char *s, size_t n, t_garbage **gc);
void		gc_free_all(t_garbage **gc);
void		*gc_calloc(size_t count, size_t size, t_garbage **gc);
void		handle_sigint(int sig);
void		prompt(char **envp);
char		*get_var_value(char *str, t_tok_info *info);
char		*expand_sing(t_tok_info *info, char *str, int *j, char *new_str);
char		*are_sing(t_tok_info *info, char *str, char *new, int *j);
char		*expand_single_quote(char *new_str,
				t_tok_info *info, int *j, char *src);
char		*expand_double_quote(char *new_str,
				t_tok_info *info, int *j, char *src);
char		*expand_str_part(t_tok_info *info, char *src);
char		*remove_single(char *new_str, t_tok_info *info, int *j, char *str);
char		*remove_double(t_tok_info *info, char *str, char *new_str, int *j);
char		*remove_qoute(t_tok_info *info, char *src);
char		*not_qout(t_tok_info *info, char *str, int *i, char *new_str);
char		*is_double(t_tok_info *info, char *str, int *i, char *new_str);
char		*is_single(t_tok_info *info, char *str, int *i, char *new_str);
char		*replace_quote_export(t_tok_info *info, char *str, int flag);
char		*replace_quote_expand(char *str, int flag);
char		*join_g(char *s1, char *s2, t_garbage **gc);
char		*join_g_char(char *s1, char c, t_garbage **gc);
char		**export_normal(t_tok_info *info,
				int *count, char *expanded_arg, char **args);
int			is_qoute(char *str);
bool		is_valid_keyname(const char *s);
char		**casa_of_export(t_tok_info *info,
				char **args, char *new_str, int *count);
char		**handle_export_p(t_tok_info *info,
				char **args, int *count, char **str);
char		**expanding(t_tok_info *info, char **str);
char		**handle_args(char **args, t_tok_info *info, char **str);
bool		is_delim(int c);
int			word_len(const char *s);
int			count_words(const char *s);
char		**gc_split_export(const char *s, t_garbage **gc);
int			count_clean_len(char *s);
char		*remove_marker(char *s, t_tok_info *info);
char		**clean_args(char **args, t_tok_info *info);
t_token		*set_curr_to_block_start(t_token *tokens, int block_start);
void		count_command_tokens(t_tok_info *info, t_token *tmp);
void		fill_command_args(t_tok_info *info, t_token *curr, char **cmd);
char		**node_command(t_tok_info *info, t_block *block);
void		init_ast_redirect_vars(t_token **tmp,
				t_tree **tree, t_redirect **files, t_tok_info *info);
void		count_redir_tokens(t_token *tmp_red,
				t_block *block, t_tok_info *info, int *j);
void		handle_heredoc_case(t_token *tmp,
				t_redirect **files_redire, t_tok_info *info);
void		handle_redirection_case(t_token *tmp,
				t_redirect **files_redire, t_tok_info *info);
char		**fill_command_and_files(t_token *tmp,
				int end, t_tok_info *info, t_redirect **files);
t_tree		*build_ast_redirect(t_block *block, t_tok_info *info);
t_tree		*not_multiple_cmd(t_tok_info *info,
				t_block *block, t_tree *new_node, int b_start);
t_tree		*command_is_block(t_tok_info *info, t_block *block);
t_tree		*handle_group_case(t_tok_info *info, t_block *block);
t_tree		*handle_cmd_case(t_tok_info *info, t_block *block);
t_tree		*handle_no_operator(t_tok_info *info, t_block *block);
t_tree		*init_tree_node(t_tok_info *info);
t_tok_info	*init_tok_info(t_garbage **gc, char *input, t_env *my_env);
int			init_redirect_info(t_tok_info *info, t_token *curr);
char		**append_arg(char **args, int count, char *new_str, t_garbage **gc);
int			get_last_block(t_block *block);
int			get_index_of_operator(t_block *blocks);
void		*syntax_error(t_token *tokens, t_tok_info *info, int *i);
t_tree		*build_ast(t_tok_info *info, int start_b, int end_b);
t_tok_info	*parcing(t_tok_info *info);
t_token		*new_token(char *value, t_type type, t_garbage **gc_garbage);
void		add_token(t_token **tokens, t_token *new);
t_redirect	*new_redire(char *value,
				t_type type, t_tok_info *info, char *ambig);
void		add_redire(t_redirect **files_redir, t_redirect *new);
int			check_is_same(char *input, t_tok_info *info, int *i);
void		*handle_operator(t_tok_info *info, int *i, char *input);
void		handle_paren(t_tok_info *info, char *input, int *i);
int			check(char *input, int i);
int			handle_string(t_tok_info *info, char *input);
t_token		*tokenazation(char *input, t_tok_info *info);
void		error_s(char *str2, int flag);
int			is_redir_operator(t_type type, int flag);
void		*error_redirection(t_token *tmp);
void		*error_pipe_statement(t_token *tmp);
void		*error_paren(t_token *tmp, t_tok_info *info);
void		add_block(t_tok_info *info, t_block **last, int start, int end);
int			handle_group_redir(t_tok_info *info, t_token **end, int last_i);
int			handle_group(t_tok_info *info,
				t_block **last, t_token **curr, int last_i);
void		handle_operator_red(t_tok_info *info,
				t_block **last, t_token **curr);
int			handle_command(t_tok_info *info,
				t_block **last, t_token **curr, int last_i);
t_block		*reduction_tokens(t_tok_info *info, int start, int last_i);
char		*expand_heredoc(t_tok_info *info, char *str, t_redirect *files);
int			execute_redirection_heredoc(t_tok_info *info,
				t_redirect *file, int fd);
char		*ft_itoa(int n, t_garbage **gc);
int			execute_redirection_append(t_redirect *file, t_tok_info *info);
int			execute_tree(t_tok_info *info, t_tree *node);
t_env		*create_env(char **envp);
int			pwd(void);
int			env(t_env *env_list);
char		*get_env_value(t_env *env, char *key);
int			cd_home(t_env *env);
int			cd_path(char *path, t_tok_info *info);
int			cd(char *type, t_env *env, t_tok_info *info);
int			env(t_env *env_list);
void		update_envo(t_env **env, char *key, char *new_value);
int			echo(char **str, t_tok_info *info);
int			unset(t_tok_info *info);
int			export(t_env *env_list);
int			ft_export(t_tok_info *info, t_tree *node);
int			ft_exit(char **str);
long		ft_atol(char *str);
int			execute_builting(t_tok_info *info, t_tree *node);
int			execute_external(t_tok_info *info, t_tree *node);
char		**get_path(t_env *my_env, t_tok_info *info);
char		**gc_split(char const *s, char c, t_garbage **gc);
char		*check_path(char **str, char *cmd, t_tok_info *info);
int			run_command(char *full_path, char **cmd, char **env);
int			check_if_key_exists(t_env *env, char *key);
int			execute_command(t_tok_info *info, t_tree *node);
int			execute_pipe(t_tok_info *info, t_tree *node);
int			execute_redirection_in(t_redirect *file, t_tok_info *info);
int			execute_redirection_out(t_redirect *file, t_tok_info *info);
int			open_heredoc(t_redirect *file);
int			*get_status_value(void);
void		update_status(int new_value);
t_env		*create_normal_enverment(char **envp);
t_env		*create_minimal_enverment(void);
void		free_env(t_env *env);
char		**ft_split(const char *s, char c);
void		close_redirect_fds(t_redirect *redir);
t_env		*create_env_node(char *key, char *value, int flag);
void		update_pwd_cpy(char *new_value);
char		*get_pwd_cpy_value(void);
int			run_heredoc_in_child(t_tok_info *info, t_tree *node);
void		execute_and_restore(t_tok_info *info);
char		*ft_strjoin_path(char *s1, char *s2, t_tok_info *info);
void		write_error(char *cmd, char *msg);
int			*get_heredoc_value(void);
void		update_heredoc_value(int new_value);
int			has_wildcard(char **args);
char		**expand_arguments(char **args, t_tok_info *info);
char		**expand_wildcards(char *pattern, t_tok_info *info);
int			is_valid_identifier(char *key);
int			handle_export_token(char *arg, t_env *env, t_tok_info *info);
int			count_array(char **arr);
char		**ft_arrjoin(char **a1, char **a2, t_tok_info *info);
char		**expand_wildcards(char *pattern, t_tok_info *info);
char		**join_string_array(char **arr,
				char *str, t_tok_info *rusage_info_v2);
void		update_env_value(t_env *env, char *key, char *value);
int			count_parts(char **parts);
char		*change_to_absolute_path(t_tok_info *info, char *path);
void		handle_pwd_error(char *path, t_tok_info *info);
char		*ft_strcpy(char *dst, char *src);
int			start_with(char *cmd);
int			sep_exist(char *str, char c);
int			list_length(t_env *env_l);
char		**env_list_to_array(t_env *env_l, t_tok_info *info);
char		**get_expanded_args(t_tree *node, t_tok_info *info);
int			open_unique_heredoc(t_redirect *files, t_tok_info *info);
char		*expand_heredoc(t_tok_info *info, char *str, t_redirect *files);
int			count_matching_files(char *pattern);
void		close_all_redirect_fds(t_tree *node);
void		increment_flag(int increment);
int			*get_fork_number(void);
int			count_fork_in_tree(t_tree *node, t_tok_info *info);
void		reset_flag(void);
int			get_forkmax(int need);
int			handle_single_heredoc(t_tok_info *info, t_redirect *files);
void		setup_heredoc_signals_in_child(void);
char		**expand_wildcards(char *pattern, t_tok_info *info);
int			execute_redirection(t_tok_info *info, t_tree *node);
int			has_wildcards_s(char *str);
int			match_pattern_s(char *pattern, char *filename);
int			count_matching_files_s(char *pattern);
char		**allocate_matches_s(char *pattern, t_tok_info *info, int *count);
void		fill_matches_s(char **matches,
				char *pattern, int count, t_tok_info *info);
char		**expand_wildcards_s(char *pattern, t_tok_info *info);
void		ft_perror(char *msg);
int			is_builtin(char *cmd, t_tok_info *info);
char		*strtolower(char *str, t_tok_info *info);
int			handle_redirection_type(t_redirect *curr, t_tok_info *info);
int			handle_wildcard(t_redirect *curr, t_tok_info *info);
void		close_all(void);
int			handle_null_input(char *input, char **envp);
int			*get_export_flag(void);
void		update_export_flag(int new_value);
void		update_back_flag(int new_value);
int			*get_back_flag(void);

#endif
