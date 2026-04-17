/*
** talker.c -- um demonstrativo de cliente com datagrama 
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SERVERPORT 4950    // a porta que os usuários vão se conectar
#define MAXLINHA 100

int lelinha(char s[], int lim);

int main(int argc, char *argv[])
{
    int sockfd;
    struct sockaddr_in seu_endereco; // informação do endereço do conector
    struct hostent *he;
    int numbytes;
    int tam;
    char s[MAXLINHA];

    if (argc != 2) {
        fprintf(stderr, "uso: talker hostname\n");
        exit(1);
    }

    if ((he = gethostbyname(argv[1])) == NULL) {  // get the host info
        herror("gethostbyname");
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    seu_endereco.sin_family = AF_INET;     // ordem do byte do host
    seu_endereco.sin_port = htons(SERVERPORT); // short, network byte order
    seu_endereco.sin_addr = *((struct in_addr *)he->h_addr);
    memset(seu_endereco.sin_zero, '\0', sizeof seu_endereco.sin_zero);

    while ((tam = lelinha(s, MAXLINHA)) > 0) {
        if ((numbytes = sendto(sockfd, s, strlen(s), 0, (struct sockaddr *)&seu_endereco, sizeof seu_endereco)) == -1)
        {
            perror("sendto");
            close(sockfd);
            exit(1);
        }

        printf("Enviado %d bytes para %s\n\n", numbytes, inet_ntoa(seu_endereco.sin_addr));
        
        // Verifica se o conteúdo do pacote é "sair"
        if (strcmp(s, "sair\n") == 0)
        {
            printf("Recebida solicitação para encerrar o servidor. Encerrando...\n");
            
            break;
        }
    }

    close(sockfd);
    return 0;
}

int lelinha(char s[], int lim)
{
    int c, i;

    for (i = 0; i < lim - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
        s[i] = c;
    if (c == '\n') {
        s[i] = c;
        ++i;
    }
    s[i] = '\0';
    return i;
}
