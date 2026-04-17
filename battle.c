#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define POP 38
#define ISLANDS 14
#define HOR 26
#define VER 26

typedef struct
{
	char type;
	int *pos;
	int life;
} Island;

typedef struct node
{
	int value;
	struct node *next;
} Node;

typedef Node *stack;

void copy_file(FILE *ifp, char *board);
void print_board(char *board, char *e_board, char mode);
void islands_check(Island *planet, char *board);
char attack(Island *planet, char *board, char *line);
int read_line(char line[], int size);
int elements(char target);
int life(Island *planet);
char z_check(Island *planet, char *board);
void ia_attack(Island *planet, char *board, stack *moves);
int player(Island *planet, char *board);
int push(stack *mystack, int value);
int pop(stack *mystack);
void clean_stack(stack *mystack);
void bubble_sort(Island *planet);
void map_generator(char *board);
int singleplayer(char mode);
int multiplayer(int argc, char *argv[]);
void test(Island *planet);

int main(int argc, char *argv[])
{
	if (argc > 1)
	{
		multiplayer(argc, argv);
	}
	else
	{
		if (singleplayer('a') == 1)
		{
			printf("\t\t\tVocê venceu!!!\n");
		}
		else
		{
			printf("\t\t\tVocê perdeu!!!\n");
		}
	}

	return 0;
}

int multiplayer(int argc, char *argv[])
{
	FILE *fp;
	char board[HOR * VER] = {[0 ...(HOR * VER - 1)] = '~'};
	char e_board[HOR * VER] = {[0 ...(HOR * VER - 1)] = '~'};

	// criar vetor com tipo de acerto inimigo

	// criar vetor com vida do inimigo

	int n = ISLANDS, turn = -1, life_power = POP;
	char mode, z_type;

	stack moves = NULL;

	Island *planet;
	planet = malloc(sizeof(Island) * ISLANDS);

	if ((fp = fopen(*++argv, "r")) == NULL)
	{
		printf("can't open %s!\n", *argv);

		return 1;
	}
	else
	{
		copy_file(fp, board);

		fclose(fp);
	}

	if (argc > 2)
		mode = *(++argv[1]);

	islands_check(planet, board);

	while (life_power)
	{
		system("clear");

		life_power = life(planet);

		if ((z_type = z_check(planet, board)) != 'A') // Criar vetor q altere o tipo de acerto inimigo para Z,tipo de ilha e coordenadas da ilha destruída, será enviado
		{
			printf("Z%c\n\n", z_type);

			if (mode == 'a')
			{
				clean_stack(&moves);
			}
		}

		// at //listener: ouvir o tipo de acerto
		// atualizar mapa inimigo, nova função
		// subitrair da vida do inimigo se Y, vida essa q começa com 38

		printf("Turno: %d   População: %d\n\n", ++turn, life_power);

		print_board(board, e_board, 'm');

		// defesa // listener: ouvir ataque inimigo
		//  talker: enviar oq acertou
		//  atualizar mapa

		// test(planet); // mostra situação das minhas ilhas.

		if (mode == 'a')
		{
			ia_attack(planet, board, &moves);
			// getchar();
		}
		else if (player(planet, board))
			break;

		// at //talker: enviar vetor com alvo, acontece dentro do tipo de jogador
	}

	while (n-- != 0)
		free(planet[n].pos);

	free(planet);

	return 0;
}

int singleplayer(char mode)
{
	char board[HOR * VER] = {[0 ...(HOR * VER - 1)] = '~'};
	char e_board[HOR * VER] = {[0 ...(HOR * VER - 1)] = '~'};

	int n = ISLANDS, turn = -1, life_power = POP, e_life_power = POP;
	char z_type;

	stack moves = NULL;
	stack e_moves = NULL;

	Island *planet;
	planet = malloc(sizeof(Island) * ISLANDS);

	map_generator(board);
	islands_check(planet, board);

	Island *e_planet;
	e_planet = malloc(sizeof(Island) * ISLANDS);

	sleep(1);

	map_generator(e_board);
	islands_check(e_planet, e_board);

	while (life_power && e_life_power)
	{
		system("clear");

		life_power = life(planet);
		e_life_power = life(e_planet);

		printf("Turno: %d\n\n", ++turn);

		printf("     População inimiga: %d	", e_life_power);
		printf("      População amiga: %d\n\n", life_power);

		print_board(board, e_board, 's');

		if ((z_type = z_check(e_planet, e_board)) != 'A')
		{
			printf("\t\tVocê destruiu totalmente Z%c!\n\n", z_type);

			if (mode == 'a')
			{
				clean_stack(&e_moves);

				sleep(2);
			}
		}

		ia_attack(planet, board, &moves);

		if ((z_type = z_check(planet, board)) != 'A')
		{
			printf("\t\tO inimigo destruiu totalmente Z%c!\n\n", z_type);

			if (mode == 'a')
				sleep(2);

			clean_stack(&moves);
		}

		if (mode == 'a')
		{
			ia_attack(e_planet, e_board, &e_moves);

			if ((turn % 20) == 0)
				sleep(2);
		}
		else
		{
			if (player(e_planet, e_board))
				break;
		}
	}

	while (n-- != 0)
	{
		free(planet[n].pos);
		free(e_planet[n].pos);
	}

	free(planet);

	free(e_planet);

	if (life_power > e_life_power)
		return 1;

	return 2;
}

char z_check(Island *planet, char *board)
{
	/*
		Checks if islands were totally destroid. When it finds one that was,
		changes the elements destroid on the map to 'Z' and returns the type
		of island.

		If it doesn't find any island destroid returns 'A' of anything.
	*/

	int test = 0, pos;
	int m = ISLANDS, size;

	while (m--)
	{
		pos = planet[m].pos[test] + planet[m].pos[test + 1] * 26;

		if (planet[m].life == 0 && board[pos] != 'Z')
		{
			size = elements(planet[m].type);

			while (test < (size))
			{
				board[pos] = 'Z';

				test = test + 2;

				pos = planet[m].pos[test] + planet[m].pos[test + 1] * 26;
			}

			return planet[m].type;
		}
	}

	return 'A';
}

int player(Island *planet, char *board)
{
	char blast = 'A';
	char target[4] = {'\0'};

	while (blast == 'A')
	{
		if (read_line(target, 3))
			return 1;

		blast = attack(planet, board, target); // attack result

		if (blast == 'A')
			printf("Alvo já atingido atire novomente!\n\n");
	}

	return 0;
}

void ia_attack(Island *planet, char *board, stack *moves)
{
	char blast = 'A'; // ANY
	char target[4] = {'\0'};
	int num, mod = 2;

	srand(time(NULL));

	while ((blast == 'A') && ((num = pop(moves)) != 0))
	{
		target[0] = 'A' + (num / HOR);
		target[1] = '0' + ((num % HOR) / 10);
		target[2] = '0' + ((num % HOR) % 10);

		blast = attack(planet, board, target);
	}

	if (life(planet) <= 12)
		mod = 1;

	while ((blast == 'A'))
	{
		num = (rand() % (VER * HOR));

		if (((num % mod) == 0))
		{
			num = (((num / HOR) % mod) == 0) ? (num) : (num + 1);

			target[0] = 'A' + (num / HOR);
			target[1] = '0' + ((num % HOR) / 10);
			target[2] = '0' + ((num % HOR) % 10);

			blast = attack(planet, board, target); // attack result
		}
	}

	if (blast == 'Y')
	{
		if (life(planet) <= 12)
		{
			if (board[num - HOR - 1] != 'X' && board[num - HOR - 1] != 'Y' && board[num - HOR - 1] != 'Z')
				if ((num - HOR - 1) >= 0 && (((num - HOR - 1) % 26) != 25))
					push(moves, num - HOR - 1);

			if (board[num + HOR - 1] != 'X' && board[num + HOR - 1] != 'Y' && board[num + HOR - 1] != 'Z')
				if ((num + HOR - 1) <= (VER * HOR) && (((num + HOR - 1) % 26) != 25))
					push(moves, num + HOR - 1);

			if (board[num - HOR + 1] != 'X' && board[num - HOR + 1] != 'Y' && board[num - HOR + 1] != 'Z')
				if ((num - HOR + 1) >= 0 && (((num - HOR + 1) % 26) != 0))
					push(moves, num - HOR + 1);

			if (board[num + HOR + 1] != 'X' && board[num + HOR + 1] != 'Y' && board[num + HOR + 1] != 'Z')
				if ((num + HOR + 1) <= (VER * HOR) && (((num + HOR + 1) % 26) != 0))
					push(moves, num + HOR + 1);
		}

		if (board[num + HOR] != 'X' && board[num + HOR] != 'Y' && board[num + HOR] != 'Z')
			if ((num + HOR) <= (VER * HOR))
				push(moves, num + HOR);

		if (board[num - HOR] != 'X' && board[num - HOR] != 'Y' && board[num - HOR] != 'Z')
			if ((num - HOR) >= 0)
				push(moves, num - HOR);

		if (board[num - 1] != 'X' && board[num - 1] != 'Y' && board[num - 1] != 'Z')
			if (((num - 1) >= 0) && (((num - 1) % 26) != 25))
				push(moves, num - 1);

		if (board[num + 1] != 'X' && board[num + 1] != 'Y' && board[num + 1] != 'Z')
			if ((num + 1) <= (VER * HOR) && (((num + 1) % 26) != 0))
				push(moves, num + 1);
	}
}

int life(Island *planet)
{
	int m = ISLANDS, population = 0;

	while (--m >= 0)
	{
		population = population + planet[m].life;
	}

	return population;
}

char attack(Island *planet, char *board, char *line)
{
	char target, c = 'A';
	int pos, i = ISLANDS, size, check = 1;

	pos = (line[1] - '0') * 10 + (line[2] - '0') + (line[0] - 'A') * HOR;

	target = board[pos];

	if (target == '~')
	{
		c = 'X';

		board[pos] = c;
	}
	else if (target != 'X' && target != 'Y' && target != 'Z')
	{
		c = 'Y';

		board[pos] = c;

		while ((--i >= 0) && check)
		{
			if ((planet[i].type == target) && check)
			{
				size = elements(target);

				while (--size >= 0)
					if ((line[0] - 'A') == planet[i].pos[size--])
						if (((line[1] - '0') * 10 + (line[2] - '0')) == planet[i].pos[size])
							--planet[i].life, check = 0;
			}
		}
	}

	return c;
}

void islands_check(Island *planet, char *board)
{
	int i = 0, j = 0, n = 0, c = 0, block, pos, check = 0;

	char board_copy[HOR * VER];

	strcpy(board_copy, board);

	for (int y = 0; y < VER; y++)
		for (int x = 0; x < HOR; x++)
		{
			switch (board_copy[x + y * HOR])
			{
			case '.':
			{
				planet[n].type = '.';

				planet[n].life = 1;

				planet[n].pos = malloc(sizeof(int) * 2);

				planet[n].pos[0] = x;
				planet[n].pos[1] = y;

				board_copy[x + y * HOR] = '~';

				n++;

				break;
			}
			case 'i':
			{
				planet[n].type = 'i';

				planet[n].life = 2;

				planet[n].pos = malloc(sizeof(int) * 4);

				if (board_copy[(x + ++i) + y * HOR] == 'i')
					;
				else
					j++, i = 0;

				block = planet[n].life;

				while (block--)
				{
					planet[n].pos[c++] = (i != 0) ? (x + i--) : x;
					planet[n].pos[c++] = ((j != 0) ? (y + j--) : y);
				}

				c--;

				while (++block < planet[n].life)
				{
					pos = planet[n].pos[c - 1] + (planet[n].pos[c] * HOR);

					board_copy[pos] = '~';

					c = c - 2;
				}

				n++, c = 0, i = 0, j = 0;

				break;
			}
			case 'I':
			{
				planet[n].type = 'I';

				planet[n].life = 4;

				planet[n].pos = malloc(sizeof(int) * 8);

				while (board_copy[(x + ++i) + y * HOR] == 'I')
					;

				if (i > 3)
					i--;
				else
					j = 3, i = 0;

				block = planet[n].life;

				while (block--)
				{
					planet[n].pos[c++] = (i != 0) ? (x + i--) : x;
					planet[n].pos[c++] = ((j != 0) ? (y + j--) : y);
				}

				c--;

				while (++block < planet[n].life)
				{
					pos = planet[n].pos[c - 1] + (planet[n].pos[c] * HOR);

					board_copy[pos] = '~';

					c = c - 2;
				}

				n++, c = 0, i = 0, j = 0;

				break;
			}
			case 'p':
			{
				planet[n].type = 'p';

				planet[n].life = 5;

				planet[n].pos = malloc(sizeof(int) * 10);

				if (board_copy[(x + ++i) + y * HOR] == 'p')
					i = 4;
				else
					j = 4, i = 0;

				block = planet[n].life;

				while (block--)
				{
					planet[n].pos[c++] = (i != 0) ? (x + i--) : x;
					planet[n].pos[c++] = ((j != 0) ? (y + j--) : y);
				}

				c--;

				while (++block < planet[n].life)
				{
					pos = planet[n].pos[c - 1] + (planet[n].pos[c] * HOR);

					board_copy[pos] = '~';

					c = c - 2;
				}

				n++, c = 0, i = 0, j = 0;

				break;
			}
			case 'q':
			{
				planet[n].type = 'q';

				planet[n].life = 4;

				planet[n].pos = malloc(sizeof(int) * 8);

				i = 1, j = 1;

				block = planet[n].life;

				while (block--)
				{
					planet[n].pos[c++] = (i >= 0) ? (x + i) : (x + j--);
					planet[n].pos[c++] = ((i-- < 0) ? (y + 1) : y);
				}

				c--;

				while (++block < planet[n].life)
				{
					pos = planet[n].pos[c - 1] + (planet[n].pos[c] * HOR);

					board_copy[pos] = '~';

					c = c - 2;
				}

				n++, c = 0, i = 0, j = 0;

				break;
			}
			case 't':
			{
				planet[n].type = 't';

				planet[n].life = 3;

				planet[n].pos = malloc(sizeof(int) * 6);

				block = planet[n].life - 1;

				planet[n].pos[c++] = x;
				planet[n].pos[c++] = y;

				if (board_copy[(x + 1) + (y + 1) * HOR] == 't')
				{
					if (board_copy[(x - 1) + (y + 1) * HOR] == 't')
					{
						check = 1, i = -1, j = 1;

						while (block--)
						{
							planet[n].pos[c++] = (i < 0) ? (x + i++) : (x + ++i);
							planet[n].pos[c++] = y + j;
						}
					}
				}

				if (board_copy[(x + 1) + (y + 1) * HOR] == 't' && check == 0)
				{
					if (board_copy[(x + 2) + (y + 0) * HOR] == 't')
					{
						check = 1, i = 2;

						while (block--)
						{
							planet[n].pos[c++] = (i > 1) ? (x + i--) : (x + i);
							planet[n].pos[c++] = (j++ == 0) ? y : (y + 1);
						}
					}
					else
					{
						check = 1, j = 2;

						while (block--)
						{
							planet[n].pos[c++] = (i++ == 0) ? x : (x + 1);
							planet[n].pos[c++] = (j > 1) ? (y + j--) : (y + j);
						}
					}
				}

				if (board_copy[(x - 1) + (y + 1) * HOR] == 't' && check == 0)
				{
					if (board_copy[(x + 0) + (y + 2) * HOR] == 't')
					{
						check = 1, j = 2;

						while (block--)
						{
							planet[n].pos[c++] = (i++ == 0) ? x : (x - 1);
							planet[n].pos[c++] = (j > 1) ? (y + j--) : (y + j);
						}
					}
				}

				c--;

				while (++block < planet[n].life)
				{
					pos = planet[n].pos[c - 1] + (planet[n].pos[c] * HOR);

					board_copy[pos] = '~';

					c = c - 2;
				}

				n++, c = 0, i = 0, j = 0, check = 0;

				break;
			}
			}
		}

	bubble_sort(planet);
}

void copy_file(FILE *ifp, char *board)
{
	char c;

	while ((c = getc(ifp)) != EOF)
	{

		if (c != ' ' && c != '	' && c != '\n')
			*board++ = c;
	}
}

void print_board(char *board, char *e_board, char mode)
{
	/*
		Prints the boards.
		mode: 'a' auto
			  's' single player
	*/

	char c;

	printf("  ");

	for (int k = 0; k < 26; k++)
		putchar('0' + (k % 10));

	printf("      ");

	for (int k = 0; k < 26; k++)
		putchar('0' + (k % 10));

	printf("\n");

	for (int j = 0; j < VER; j++)
	{
		printf("%c ", 'A' + j);

		for (int i = 0; i < HOR; i++)
		{
			if (mode == 'm')
			{
				putchar(*e_board++);
			}
			else
			{
				c = *e_board++;

				if ((c == 'Y') || (c == 'Z') || (c == 'X'))
				{
					putchar(c);
				}
				else
				{
					putchar('~');
				}
			}
		}

		printf("	%c ", 'A' + j);

		for (int i = 0; i < HOR; i++)
			putchar(*board++);

		putchar('\n');
	}

	putchar('\n');
}

int read_line(char line[], int size)
{
	int c, i = 0, check = 1, s = size;

	while (check)
	{
		printf("Digite um alvo: ");

		while (--s >= 0 && (c = getchar()) != EOF && c != '\n')
			line[i++] = c;

		line[i] = '\0';

		i = 0,
		s = size;

		if (line[0] >= 'A' && line[0] <= 'Z')
		{
			if (line[1] >= '0' && line[1] <= '1')
			{
				if (line[2] >= '0' && line[2] <= '9')
					check = 0, putchar('\n');
			}
			else if (line[1] == '2')
				if (line[2] >= '0' && line[2] <= '5')
					check = 0, putchar('\n');
		}

		while ((c = getchar()) != '\n' && c != EOF)
			check = 1;

		if (c == EOF)
		{
			putchar('\n');

			return 1;
		}

		if (check)
			printf("Alvo inválido!\n\n");
	}

	return 0;
}

int elements(char target)
{
	int size;

	switch (target)
	{
	case '.':
		size = 1 * 2;
		break;
	case 'i':
		size = 2 * 2;
		break;
	case 'I':
		size = 4 * 2;
		break;
	case 'p':
		size = 5 * 2;
		break;
	case 'q':
		size = 4 * 2;
		break;
	case 't':
		size = 3 * 2;
		break;
	}

	return size;
}

int push(stack *mystack, int value)
{
	/*
		Adds element to the stack.
	*/
	Node *newnode = malloc(sizeof(Node));

	if (newnode == NULL)
		return 0;

	newnode->value = value;

	newnode->next = *mystack;

	*mystack = newnode;

	return 1;
}

int pop(stack *mystack)
{
	/*
		Removes element from the stack and returns its value.
	*/

	if (*mystack == NULL)
		return 0;

	int result = (*mystack)->value;
	Node *tmp = *mystack;

	*mystack = (*mystack)->next;

	free(tmp);

	return result;
}

void clean_stack(stack *mystack)
{
	while (pop(mystack))
		;
}

void test(Island *planet)
{
	int test = 0;
	int m = ISLANDS, size;

	while (m--)
	{
		size = elements(planet[m].type);

		printf("%c, %d\n", planet[m].type, planet[m].life);

		while (test < size)
		{
			printf("(%d, %d) ", planet[m].pos[test], planet[m].pos[test + 1]);

			test = test + 2;
		}

		putchar('\n');

		test = 0;
	}
}

void bubble_sort(Island *planet)
{
	Island tmp;

	for (int j = ISLANDS; j > 0; --j)
		for (int i = 0; i < (j - 1); i++)
			if (planet[i].life > planet[i + 1].life)
			{
				tmp = planet[i];

				planet[i] = planet[i + 1];

				planet[i + 1] = tmp;
			}
}

void map_generator(char *board)
{
	int i = 0, c, rot, test, d;

	srand(time(NULL));
	// '.'
	while (i < 4)
	{
		c = rand() % (VER * HOR);

		if (board[c] == '~')
		{
			board[c] = '.';

			++i;
		}
	}

	i = 0;
	// 'i'
	while (i < 2)
	{
		c = rand() % (VER * HOR);

		rot = rand() % (2);

		if (rot)
		{
			if (((c + 1) <= (VER * HOR)) && (((c + 1) % 26) != 0))
			{
				if (board[c] == '~' && board[c + 1] == '~')
				{
					board[c] = 'i';

					board[c + 1] = 'i';

					++i;
				}
			}
		}
		else
		{
			if ((c + HOR) <= (VER * HOR))
			{
				if (board[c] == '~' && board[c + HOR] == '~')
				{
					board[c] = 'i';

					board[c + HOR] = 'i';

					++i;
				}
			}
		}
	}

	i = 0;
	// 'I'
	while (i < 2)
	{
		c = rand() % (VER * HOR);

		rot = rand() % (2);

		test = 1;

		if (rot)
		{
			if (((c + 1) <= (VER * HOR)) && (((c + 3) % 26) > 2))
			{

				for (int j = 0; j < 4; j++)
					if (board[c + j] != '~')
						test = 0;

				if (test)
				{
					for (int k = 0; k < 4; k++)
						board[c + k] = 'I';

					++i;
				}
			}
		}
		else
		{
			if ((c + HOR) <= (VER * HOR))
			{
				for (int j = 0; j < 4; j++)
					if (board[c + HOR * j] != '~')
						test = 0;

				if (test)
				{
					for (int k = 0; k < 4; k++)
						board[c + HOR * k] = 'I';

					++i;
				}
			}
		}
	}

	i = 0;
	// 'p'
	while (i < 1)
	{
		c = rand() % (VER * HOR);

		rot = rand() % (2);

		test = 1;

		if (rot)
		{
			if (((c + 1) <= (VER * HOR)) && (((c + 5) % 26) > 4))
			{

				for (int j = 0; j < 5; j++)
					if (board[c + j] != '~')
						test = 0;

				if (test)
				{
					for (int k = 0; k < 5; k++)
						board[c + k] = 'p';

					++i;
				}
			}
		}
		else
		{
			if ((c + HOR) <= (VER * HOR))
			{
				for (int j = 0; j < 5; j++)
					if (board[c + HOR * j] != '~')
						test = 0;

				if (test)
				{
					for (int k = 0; k < 5; k++)
						board[c + HOR * k] = 'p';

					++i;
				}
			}
		}
	}

	i = 0;
	// 'q'
	while (i < 2)
	{
		c = rand() % (VER * HOR);

		test = 1;

		if ((((c + 1) % 26) > 0) && ((c + HOR) <= (VER * HOR)))
		{
			for (int j = 0; j < 2; j++)
			{
				d = (j == 0) ? HOR : 1;

				if ((board[c + j] != '~') || (board[c + HOR * j + d] != '~'))
					test = 0;
			}

			if (test)
			{
				for (int k = 0; k < 2; k++)
				{
					d = (k == 0) ? HOR : 1;

					board[c + k] = 'q';

					board[c + HOR * k + d] = 'q';
				}

				++i;
			}
		}
	}

	i = 0;
	// 't'
	while (i < 3)
	{
		c = rand() % (VER * HOR);

		rot = rand() % (4);

		test = 1;

		if (rot == 1) // up triangle
		{
			if (((c + 2) <= (VER * HOR)) && (((c + 2) % 26) > 2) && ((c - HOR + 1) >= 0))
			{

				for (int j = 0; j < 3; j++)
				{
					d = (j == 1) ? HOR : 0;

					if (board[c + j - d] != '~')
						test = 0;
				}

				if (test)
				{
					for (int k = 0; k < 3; k++)
					{
						d = (k == 1) ? HOR : 0;

						board[c + k - d] = 't';
					}

					++i;
				}
			}
		}
		else if (rot == 2) // down triangle
		{
			if (((c + 2) <= (VER * HOR)) && (((c + 2) % 26) > 2) && ((c + HOR + 1) <= (VER * HOR)))
			{

				for (int j = 0; j < 3; j++)
				{
					d = (j == 1) ? HOR : 0;

					if (board[c + j + d] != '~')
						test = 0;
				}

				if (test)
				{
					for (int k = 0; k < 3; k++)
					{
						d = (k == 1) ? HOR : 0;

						board[c + k + d] = 't';
					}

					++i;
				}
			}
		}
		else if (rot == 3) // 90 triangle
		{
			if (((c + HOR * 2) <= (VER * HOR)) && (((c + HOR + 1) % 26) != 0))
			{
				for (int j = 0; j < 3; j++)
				{
					d = (j == 1) ? 1 : 0;

					if (board[c + HOR * j + d] != '~')
						test = 0;
				}

				if (test)
				{
					for (int k = 0; k < 3; k++)
					{
						d = (k == 1) ? 1 : 0;

						board[c + HOR * k + d] = 't';
					}

					++i;
				}
			}
		}
		else // -90 down triangle
		{
			if (((c + HOR * 2) <= (VER * HOR)) && (((c + HOR - 1) % 26) != 25))
			{

				for (int j = 0; j < 3; j++)
				{
					d = (j == 1) ? 1 : 0;

					if (board[c + HOR * j - d] != '~')
						test = 0;
				}

				if (test)
				{
					for (int k = 0; k < 3; k++)
					{
						d = (k == 1) ? 1 : 0;

						board[c + HOR * k - d] = 't';
					}

					++i;
				}
			}
		}
	}
}
