#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "buscador.h"

#define TAMANHO 10000


Bool ehLetra(char c){
    unsigned char u = (unsigned char) c;
    if(isalnum(u) || u >= 128) return True;
    return False;
}

void normaliza(char* s){
    int i;
    int j = 0;
    for(i = 0; s[i] != '\0'; i++){
        if(ehLetra(s[i])){
            s[j] = tolower((unsigned char) s[i]);
            j++;
        }
    }
    s[j] = '\0';
}

void indexa(int usaArvore, Arvore* arvore, Lista* lista, char* palavra, int numLinha){
    if(usaArvore) insereArvore(arvore, palavra, numLinha);
    else insereLista(lista, palavra, numLinha);
}

int main(int argc, char ** argv){

	FILE * in;
	char * linha;
	char * quebra_de_linha;
	char palavra[TAMANHO +1];	
	int contador_linha;
    int tamPalavra;
    
    char ** texto;
    int tamTexto;
    
    int usaArvore;
    Arvore * arvore = NULL;
    Lista * lista = NULL;
    
    char entrada[TAMANHO +1];
    char cmd[TAMANHO +1];
    char arg[TAMANHO +1];
    char extra[TAMANHO +1];
    char original[TAMANHO +1];
    Registro * achou;
    
    int i;
    int n;

	if(argc != 3){
		printf("Uso: %s <arquivo> <lista|arvore>\n", argv[0]);
		return 1;
	}

	if(strcmp(argv[2], "arvore") == 0) usaArvore = True;
	else if(strcmp(argv[2], "lista") == 0) usaArvore = False;
	else {
		printf("Tipo de indice invalido: use 'lista' ou 'arvore'.\n");
		return 1;
	}

	in = fopen(argv[1], "r");
	if(in == NULL){
		printf("Nao foi possivel abrir o arquivo '%s'.\n", argv[1]);
		return 1;
	}

	if(usaArvore) arvore = criarArvore();
	else lista = criaLista(100);

	tamTexto = 100;
	texto = (char **) malloc(sizeof(char *) * tamTexto);
	contador_linha = 0;
	linha = (char *) malloc((TAMANHO + 1) * sizeof(char));

	while(fgets(linha, TAMANHO, in)){

		if( (quebra_de_linha = strrchr(linha, '\n')) ) *quebra_de_linha = 0;

		if(contador_linha == tamTexto){
			tamTexto = tamTexto * 2;
			texto = (char **) realloc(texto, sizeof(char *) * tamTexto);
		}
		texto[contador_linha] = (char *) malloc(strlen(linha) + 1);
		strcpy(texto[contador_linha], linha);
		contador_linha++;

		tamPalavra = 0;
		for(i = 0; linha[i] != '\0'; i++){
			if(linha[i] == ' ' || linha[i] == '\t' || linha[i] == '\r' || linha[i] == '-'){
				if(tamPalavra > 0){
					palavra[tamPalavra] = '\0';
					indexa(usaArvore, arvore, lista, palavra, contador_linha);
					tamPalavra = 0;
				}
			} else if(ehLetra(linha[i])){
				palavra[tamPalavra] = tolower((unsigned char) linha[i]);
				tamPalavra++;
			}
		}

		if(tamPalavra > 0){
			palavra[tamPalavra] = '\0';
			indexa(usaArvore, arvore, lista, palavra, contador_linha);
		}
	}
	fclose(in);

	printf("Arquivo: '%s'\n", argv[1]);
	printf("Tipo de indice: '%s'\n", argv[2]);
	printf("Numero de linhas no arquivo: %d\n", contador_linha);
	if(usaArvore){
		printf("Total de palavras unicas indexadas: %d\n", arvore->qtd);
		printf("Altura da arvore: %d\n", arvore->altura);
	} else {
		printf("Total de palavras unicas indexadas: %d\n", lista->qtdAtual);
	}
	printf("Numero de comparacoes realizadas para a construcao do indice: %ld\n", comparacoes);

	// comandos do usuario
	while(1){
		printf("> ");
		if(fgets(entrada, TAMANHO, stdin) == NULL) break;

		cmd[0] = arg[0] = extra[0] = '\0';
		n = sscanf(entrada, "%s %s %s", cmd, arg, extra);

		if(n <= 0) continue; // linha vazia

		if(n == 1 && strcmp(cmd, "fim") == 0) break;

		if(n == 2 && strcmp(cmd, "busca") == 0){
			strcpy(original, arg);
			normaliza(arg);

			comparacoes = 0;
			achou = NULL;
			if(arg[0] != '\0'){
				if(usaArvore) achou = buscarArvore(arvore, arg);
				else achou = buscaLista(lista, arg);
			}

			if(achou != NULL){
				printf("Existem %d ocorrências da palavra '%s' na(s) seguinte(s) linha(s):\n",
					achou->ocorrencias, original);
				for(i = 0; i < achou->numLinhas; i++)
					printf("%05d: %s\n", achou->linhas[i], texto[achou->linhas[i] - 1]);
			} else {
				printf("Palavra '%s' nao encontrada.\n", original);
			}
			printf("Numero de comparacoes: %ld\n", comparacoes);
		} else {
			printf("Opcao invalida!\n");
		}
	}

	// libera a memoria
	if(usaArvore) liberaArvore(arvore);
	else liberaLista(lista);
	for(i = 0; i < contador_linha; i++) free(texto[i]);
	free(texto);
	free(linha);
    
    // fim :D
	return 0;
}
