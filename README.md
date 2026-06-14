*This project has been created as part of the 42 curriculum by <marbelas>*

DESCRIPTION:
get next line se trata de uma função que quebra um texto recebido por file descriptor em linhas. 

INSTRUCTIONS:

--> Para compilar:
gcc -Wall -Werror -Wextra D BUFFER_SIZE=42 

--> Para testar: 
Primeiro é necessario a criação de um arquivo de texto
Em seguida a criação de uma main como essa(feito com IA): 

#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

static void	test_file(const char *filename)
{
	int		fd;
	char	*line;
	int		i;

	printf("\n=== Teste: arquivo '%s' ===\n", filename);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		printf("  [ERRO] Nao foi possivel abrir o arquivo.\n");
		return ;
	}
	i = 1;
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("  Linha %2d: %s", i++, line);
		if (line[ft_strlen(line) - 1] != '\n')
			printf("\n");
		free(line);
	}
	printf("  [FIM] %d linha(s) lidas.\n", i - 1);
	close(fd);
}

/* Testa leitura do stdin */
static void	test_stdin(void)
{
	char	*line;
	int		i;

	printf("\n=== Teste: stdin (digite linhas, Ctrl+D para encerrar) ===\n");
	i = 1;
	while ((line = get_next_line(0)) != NULL)
	{
		printf("  Linha %2d: %s", i++, line);
		free(line);
	}
	printf("  [FIM] %d linha(s) lidas.\n", i - 1);
}

/* Testa fd invalido */
static void	test_invalid_fd(void)
{
	char	*line;

	printf("\n=== Teste: fd invalido (-1) ===\n");
	line = get_next_line(-1);
	if (line == NULL)
		printf("  [OK] Retornou NULL para fd = -1.\n");
	else
	{
		printf("  [FALHA] Retornou algo para fd invalido: %s\n", line);
		free(line);
	}
}

/* Testa arquivo vazio */
static void	test_empty_file(void)
{
	int		fd;
	char	*line;

	printf("\n=== Teste: arquivo vazio (empty.txt) ===\n");
	fd = open("empty.txt", O_RDONLY | O_CREAT, 0644);
	if (fd < 0)
	{
		printf("  [ERRO] Nao foi possivel criar/abrir empty.txt.\n");
		return ;
	}
	close(fd);
	fd = open("empty.txt", O_RDONLY);
	line = get_next_line(fd);
	if (line == NULL)
		printf("  [OK] Retornou NULL para arquivo vazio.\n");
	else
	{
		printf("  [FALHA] Retornou: %s\n", line);
		free(line);
	}
	close(fd);
}

int	main(int argc, char **argv)
{
	printf("==============================\n");
	printf("   TESTES - get_next_line\n");
	printf("   BUFFER_SIZE = %d\n", BUFFER_SIZE);
	printf("==============================\n");

	test_invalid_fd();
	test_empty_file();

	if (argc > 1)
	{
		int i = 1;
		while (i < argc)
			test_file(argv[i++]);
	}
	else
		test_stdin();

	printf("\n==============================\n");
	printf("   Testes concluidos.\n");
	printf("==============================\n");
	return (0);
}

RESOURCES:
Para a realização do projeto usei o blog acelera para entender e criar o esqueleto, manual e consultas com outros cadetes. IA foi utilizada para duvidas pontuais, testes e correção de bugs. 