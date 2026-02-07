/*Projeto 2*/
/*Joao Fidalgo*/ 
/*ist1103471*/

/*Este projeto é a continuacao do primeiro projeto de IAED 2021/2022, e apenas
tem duas novas funcionalidades adiocionadas. Como tal, as funcoes que foram 
introduzidas ou alteradas, estao devidamente identificadas e explicadas com 
docstrings.*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NUM_AEROPORTOS 40	/* número máximo de areoportos */
#define MAX_NUM_VOOS 30000	/* número máximo de voos */

#define MAX_CODIGO_AEROPORTO 4	/* dimensão do código do aeroporto */
#define MAX_NOME_PAIS 31	/* dimensão do nome do pais */
#define MAX_NOME_CIDADE 51	/* dimensão do nome da cidade */

#define MAX_CODIGO_VOO 7	/* dimensão do código do voo */
#define MAX_DATA 11		/* dimensão da data */
#define MAX_HORA 6		/* dimensão da hora */

#define NAO_EXISTE -1		/* código de erro */

#define ANO_INICIO 2022		/* ano inicial do sistema */
#define DIAS_ANO 365		/* número de dias no ano */
#define HORAS_DIA 24		/* número de horas por dia */
#define MINUTOS_HORA 60		/* número de minutos numa hora */                   
#define MINUTOS_DIA 1440	/* número de minutos do dia */

#define TRUE 1			/* verdadeiro */
#define FALSE 0			/* falso */

#define MAX_INSTR 65535  /* número máximo de carateres de uma instruções*/


/* Tipos de Dados */

typedef struct {
	char id[MAX_CODIGO_AEROPORTO];
	char pais[MAX_NOME_PAIS];
	char cidade[MAX_NOME_CIDADE];
	int numVoos;
} Aeroporto;

typedef struct {
	int dia;
	int mes;
	int ano;
} Data;

typedef struct {
	int hora;
	int minuto;
} Hora;

typedef struct {
	char id[MAX_CODIGO_VOO];
	char partida[MAX_CODIGO_AEROPORTO];
	char chegada[MAX_CODIGO_AEROPORTO];
	Data data;
	Hora hora;
	Hora duracao;
	int capacidade;
	int lotacao;                 /*número atual de reservas de um voo*/
	int horaPartida;
	int horaChegada;
} Voo;

typedef struct {                  
	char *id_reserva;             /*ponteiro para string do código da reserva*/
	char id_voo[MAX_CODIGO_VOO];  /*ID do voo em que é feita a reserva*/
	Data data;					  /*data de partida do voo*/
	int n_passageiros;			  /*número de passageiros da reserva*/ 
} Reserva;

typedef struct Node{ 
	Reserva reserva;			 
	struct Node *proxima; 	     /*ponteiro para o próximo nó da lista*/
} Node;


/* Variaveis Globais */
Node *head = NULL;
Node* ordenada = NULL;

int _numAeroportos = 0;		/* número de aeroportos introduzidos */
Aeroporto _aeroportos[MAX_NUM_AEROPORTOS];	/* vetor de aeroportos */

int _numVoos = 0		/* número de voos introduzidos */;
Voo _voos[MAX_NUM_VOOS];	/* vetor de voos */

Data _hoje = { 1, 1, 2022 };	/* data atual do sistema */

const int _diasMesAc[] =	/* dias acumulados por mês (jan=1) */
	{ 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };


/* Funções memória */

/*A função EliminaLista, nao recebe argumentos e nao retorna nada. Esta função
tem como objetivo eliminar a lista global que guarda as informações das
reservas. Como, ao longo, do programa se aloca memória para o aumento da lista,
quando se elimina a mesma é também necessário libertar a memória previamente
alocada.*/
void EliminaLista(){

	Node *aux;
   	while (head != NULL){
		aux = head;
       	head = head->proxima;
		free(aux->reserva.id_reserva);		/*libertação da memória alocada*/ 
    	free(aux);							/*para o ID da reserva e para o*/
											/*Node que guarda a informação da*/ 
    }										/*mesma reserva*/
}


/*A função noMemoryStrings recebe como argumento um ponteiro para uma string,
que no contexto do projeto, será um ID de uma reserva, e não devolve nada. 
Esta função verifica , depois da alocação de memória para este ID, se a memória
foi excedida. E caso isso aconteça, a execução do programa acaba, e como tal é
necessário eliminar a lista com as informações das reservas.*/
void noMemoryStrings(char *str){

	if(str == NULL){             /*ponteiro aponta para NULL, caso não seja*/
		EliminaLista();			/*possível alocar memória, por falta da mesma*/
		printf("no memory\n");
		exit(1);
	}
}


/*A função noMemoryNodes é igual à função noMemoryStrings, apenas muda no tipo
de argumento, pois em vez de verificar se memória foi excedida por uma string,
verifica se foi excedida por um Node.*/
void noMemoryNodes(Node *node){
	
	if(node == NULL){			/*ponteiro aponta para NULL, caso não seja*/
		EliminaLista();			/*possível alocar memória, por falta da mesma*/
		printf("no memory\n");
		exit(1);
	}
}



/* Funcoes Leitura */

Hora leHora() {
	Hora h;
	scanf("%d:%d", &h.hora, &h.minuto);
	return h;
}


Data leData() {
	Data d;
	scanf("%d-%d-%d", &d.dia, &d.mes, &d.ano);
	return d;
}


int leProximaPalavra(char str[]) {
	char c = getchar();
	int i = 0;
	while (c == ' ' || c == '\t')
		c = getchar();
	while (c != ' ' && c != '\t' && c != '\n') {
		str[i++] = c;
		c = getchar();
	}
	str[i] = '\0';
	return (c == '\n');
}


void lePalavraAteFimDeLinha(char str[]) {
	char c = getchar();
	int i = 0;
	while (c == ' ' || c == '\t')
		c = getchar();
	while (c != '\n') {
		str[i++] = c;
		c = getchar();
	}
	str[i] = '\0';
}


void leAteFimDeLinha() {
	char c = getchar();
	while (c != '\n')
		c = getchar();
}


/*A função leCodigoReserva não recebe nenhum argumento, e devolve um ponteiro
para um string, que neste caso será um ID de uma reserva. Como o tamanho do ID
não é delimitado superiormente, e admitindo que as instruções não excedem os
65535 carateres (MAX_INSTR), aloca-se memória para uma string de tamanho igual
a este limite, e ocupa-se então os indices dessa string com os carateres do
input até ao próximo espaço. Por fim realoca-se a memória alocada, para a 
memória estritamente necessária.*/
char* leCodigoReserva(){
	char* str = (char*) malloc(sizeof(char)*MAX_INSTR);
	int car = getchar();
	int i = 0;
	noMemoryStrings(str);   /*Caso a alocação de memória exceda a memória*/

	while (car == ' ' || car == '\t')
		car = getchar();
	while (car != ' ' && car != '\t' && car != '\n') {
		str[i++] = car;
		car = getchar();
	}

	str[i] = '\0';     /*adição do \0, para ser reconhecido como uma string*/

	str = (char*) realloc(str,(strlen(str) + 1) * sizeof(char));				
	return str;
}


/* Funcoes Datas e Horas */

void mostraData(Data d) {
	if (d.dia < 10)
		printf("0");
	printf("%d-", d.dia);
	if (d.mes < 10)
		printf("0");
	printf("%d-%d", d.mes, d.ano);
}


void mostraHora(Hora h) {
	if (h.hora < 10)
		printf("0");
	printf("%d:", h.hora);
	if (h.minuto < 10)
		printf("0");
	printf("%d", h.minuto);
}


int converteDataNum(Data d) {
	return (d.ano - ANO_INICIO) * DIAS_ANO + _diasMesAc[d.mes - 1] +
		d.dia - 1;
}


int converteHoraNum(Hora h) {
	return ((h.hora * MINUTOS_HORA) + h.minuto);
}


int converteDataHoraNum(Data d, Hora h) {
	return converteDataNum(d) * MINUTOS_DIA + converteHoraNum(h);
}


Hora converteNumHora(int num) {
	Hora h;
	h.minuto = num % MINUTOS_HORA;
	h.hora = ((num - h.minuto) / MINUTOS_HORA) % HORAS_DIA;
	return h;
}


Data converteNumData(int num) {
	Data d;
	int i = 0;
	num = (num - (num % MINUTOS_DIA)) / MINUTOS_DIA;
	d.ano = (num / DIAS_ANO) + ANO_INICIO;
	num = num - ((d.ano - ANO_INICIO) * DIAS_ANO);
	while (i <= 11 && num >= _diasMesAc[i])
		i++;
	d.mes = i;
	d.dia = num - _diasMesAc[i - 1] + 1;
	return d;
}


int validaData(Data d) {
	int numData = converteDataNum(d);
	Data proximoAno = _hoje;
	proximoAno.ano++;
	return !(numData < converteDataNum(_hoje)
		 || numData > converteDataNum(proximoAno));
}


int validaHora(Hora h) {
	return !(h.hora > 12 || (h.hora == 12 && h.minuto > 0));
}


/* Algoritmo de ordenação BubbleSort */

void bubbleSort(int indexes[], int size, int (*cmpFunc) (int a, int b)) {
  int i, j, done;
  
  for (i = 0; i < size-1; i++){
    done=1;
    for (j = size-1; j > i; j--) 
      if ((*cmpFunc)(indexes[j-1], indexes[j])) {
	int aux = indexes[j];
	indexes[j] = indexes[j-1];
	indexes[j-1] = aux;
	done=0;
      }
    if (done) break;
  }
}


/* Funcoes Aeroportos */


int aeroportoInvalido(char id[]) {
	int i;
	for (i = 0; id[i] != '\0'; i++)
		if (!(id[i] >= 'A' && id[i] <= 'Z'))
			return TRUE;
	return FALSE;
}


int encontraAeroporto(char id[]) {
	int i;
	for (i = 0; i < _numAeroportos; i++)
		if (!strcmp(id, _aeroportos[i].id))
			return i;
	return NAO_EXISTE;
}


void adicionaAeroporto() {
	Aeroporto a;

	leProximaPalavra(a.id);
	leProximaPalavra(a.pais);
	lePalavraAteFimDeLinha(a.cidade);

	if (aeroportoInvalido(a.id))
		printf("invalid airport ID\n");
	else if (_numAeroportos == MAX_NUM_AEROPORTOS)
		printf("too many airports\n");
	else if (encontraAeroporto(a.id) != NAO_EXISTE)
		printf("duplicate airport\n");
	else {
		strcpy(_aeroportos[_numAeroportos].id, a.id);
		strcpy(_aeroportos[_numAeroportos].pais, a.pais);
		strcpy(_aeroportos[_numAeroportos].cidade, a.cidade);
		_aeroportos[_numAeroportos].numVoos = 0;
		_numAeroportos++;
		printf("airport %s\n", a.id);
	}
}


void mostraAeroporto(int index) {
	printf("%s %s %s %d\n", _aeroportos[index].id,
	       _aeroportos[index].cidade, _aeroportos[index].pais,
	       _aeroportos[index].numVoos);
}


int cmpAeroportos(int a, int b) {
  return (strcmp(_aeroportos[a].id, _aeroportos[b].id) > 0);
}


void listaTodosAeroportos() {
	int i;
	int indexAeroportos[MAX_NUM_AEROPORTOS];

	for (i = 0; i < _numAeroportos; i++)
		indexAeroportos[i] = i;

	bubbleSort(indexAeroportos, _numAeroportos, cmpAeroportos);

	for (i = 0; i < _numAeroportos; i++)
		mostraAeroporto(indexAeroportos[i]);
}


void listaAeroportos() {
	char id[MAX_CODIGO_AEROPORTO];
	int indexAeroporto, ultima = 0;

	ultima = leProximaPalavra(id);
	if (strlen(id) == 0)
		listaTodosAeroportos();
	else {
		while (strlen(id) != 0) {
			indexAeroporto = encontraAeroporto(id);
			if (indexAeroporto == NAO_EXISTE)
				printf("%s: no such airport ID\n", id);
			else
				mostraAeroporto(indexAeroporto);
			if (!ultima)
				ultima = leProximaPalavra(id);
			else
				break;
		}
	}
}


/*A função atualizaVoosAeroporto, recebe um voo como argumento e não devolve
 nada. A sua funcionalidade é subtrair 1, ao número de voos do aeroproto do
qual o mesmo voo parte.*/
void atualizaVoosAeroporto(Voo voo){
	int i = encontraAeroporto(voo.partida);
	_aeroportos[i].numVoos--;

}


/* Funcoes Voos */

void mostraVoo(int index) {
	printf("%s %s %s ", _voos[index].id, _voos[index].partida,
	       _voos[index].chegada);
	mostraData(_voos[index].data);
	printf(" ");
	mostraHora(_voos[index].hora);
	printf("\n");
}

void mostraVooPartida(int index) {
	printf("%s %s ", _voos[index].id, _voos[index].chegada);
	mostraData(_voos[index].data);
	printf(" ");
	mostraHora(_voos[index].hora);
	printf("\n");
}

void mostraVooChegada(int index) {
	Hora h = converteNumHora(_voos[index].horaChegada);
	printf("%s %s ", _voos[index].id, _voos[index].partida);
	mostraData(converteNumData(_voos[index].horaChegada));
	printf(" ");
	mostraHora(h);
	printf("\n");
}



int encontraVoo(char id[], Data d) {
	int numData = converteDataNum(d);
	int i;

	for (i = 0; i < _numVoos; i++)
		if (!strcmp(id, _voos[i].id)
		    && numData == converteDataNum(_voos[i].data))
			return i;
	return NAO_EXISTE;
}


int validaIDVoo(char id[]) {
	int i = 0, l = strlen(id);
	if (l < 3)
		return FALSE;
	for (i = 0; i < 2; i++)
		if (!(id[i] >= 'A' && id[i] <= 'Z'))
			return FALSE;

	while (id[i] != '\0') {
		if (!(id[i] >= '0' && id[i] <= '9'))
			return FALSE;
		i++;
	}
	return TRUE;
}

int validaVoo(Voo v) {
	if (validaIDVoo(v.id) == FALSE)
		printf("invalid flight code\n");
	else if (encontraVoo(v.id, v.data) != NAO_EXISTE)
		printf("flight already exists\n");
	else if (encontraAeroporto(v.partida) == NAO_EXISTE)
		printf("%s: no such airport ID\n", v.partida);
	else if (encontraAeroporto(v.chegada) == NAO_EXISTE)
		printf("%s: no such airport ID\n", v.chegada);
	else if (_numVoos == MAX_NUM_VOOS)
		printf("too many flihts\n");
	else if (validaData(v.data) == FALSE)
		printf("invalid date\n");
	else if (validaHora(v.duracao) == FALSE)
		printf("invalid duration\n");
	else if (v.capacidade < 10)         /*capacidade sem limite superior*/ 
		printf("invalid capacity\n");
	else
		return TRUE;
	return FALSE;
}

void criaVoo(Voo v) {
	strcpy(_voos[_numVoos].id, v.id);
	strcpy(_voos[_numVoos].partida, v.partida);
	strcpy(_voos[_numVoos].chegada, v.chegada);
	_voos[_numVoos].data = v.data;
	_voos[_numVoos].hora = v.hora;
	_voos[_numVoos].duracao = v.duracao;
	_voos[_numVoos].capacidade = v.capacidade;
	_voos[_numVoos].lotacao = 0;
	_voos[_numVoos].horaPartida =
		converteDataHoraNum(_voos[_numVoos].data,
				    _voos[_numVoos].hora);
	_voos[_numVoos].horaChegada =
		_voos[_numVoos].horaPartida +
		converteHoraNum(_voos[_numVoos].duracao);
	_numVoos++;
}

void adicionaListaVoos() {
	Voo v;
	int i;

	if (leProximaPalavra(v.id)) {
		for (i = 0; i < _numVoos; i++)
			mostraVoo(i);
		return;
	} else {
		leProximaPalavra(v.partida);
		leProximaPalavra(v.chegada);
		v.data = leData();
		v.hora = leHora();
		v.duracao = leHora();
		scanf("%d", &v.capacidade);
		leAteFimDeLinha();
	}

	if (validaVoo(v))
		criaVoo(v);
}


int cmpVoosPartida(int a, int b) {
	return (_voos[a].horaPartida > _voos[b].horaPartida);
}


int cmpVoosChegada(int a, int b) {
	return (_voos[a].horaChegada > _voos[b].horaChegada);
}


void listaVoosPartida() {
	int indexVoos[MAX_NUM_VOOS], i, n = 0;
	char partida[MAX_CODIGO_AEROPORTO];

	lePalavraAteFimDeLinha(partida);

	if (encontraAeroporto(partida) == NAO_EXISTE)
		printf("%s: no such airport ID\n", partida);

	for (i = 0; i < _numVoos; i++) {
		if (!strcmp(_voos[i].partida, partida))
			indexVoos[n++] = i;
	}

	bubbleSort(indexVoos, n, cmpVoosPartida);

	for (i = 0; i < n; i++)
		mostraVooPartida(indexVoos[i]);
}


void listaVoosChegada() {
	int indexVoos[MAX_NUM_VOOS], i, n = 0;
	char chegada[MAX_CODIGO_AEROPORTO];

	lePalavraAteFimDeLinha(chegada);

	if (encontraAeroporto(chegada) == NAO_EXISTE)
		printf("%s: no such airport ID\n", chegada);

	for (i = 0; i < _numVoos; i++) {
		if (!strcmp(_voos[i].chegada, chegada))
			indexVoos[n++] = i;
	}

	bubbleSort(indexVoos, n, cmpVoosChegada);

	for (i = 0; i < n; i++)
		mostraVooChegada(indexVoos[i]);
}


void alteraData() {
	Data d;

	d = leData();
	leAteFimDeLinha();
	if (validaData(d) == FALSE)
		printf("invalid date\n");
	else {
		_hoje = d;
		mostraData(_hoje);
		printf("\n");
	}
}


/*A função EncontraVoos recebe uma string como argumento, que no contexto deste
projeto será um código de um voo, e devolve o índice do voo caso exista,
independente da sua data. Caso não exista devolve NAO_EXISTE.*/
int EncontraVoos(char IDvoo[]) {
	int i;

	for (i = 0; i < _numVoos; i++)
		if (strcmp(IDvoo, _voos[i].id) == 0)
			return i;
	return NAO_EXISTE;
}

/*A função aumentaLotacaoVoo recebe uma reserva como argumento, e não devolve
nada. Esta função tem como objetivo acrescentar o número de passageiros de uma
reserva à lotação de um voo.*/
void aumentaLotacaoVoo(Reserva reserva){

	int i = encontraVoo(reserva.id_voo, reserva.data);
	_voos[i].lotacao += reserva.n_passageiros;
}


/*A função diminuiLotacao recebe uma reserva como argumento e não retorna nada.
O propósito desta função é retirar à lotação de um voo, o número de passageiros
que a reserva dada tinha. Esta função é utilizada quando se pretende apagar uma
reserva do sistema. */
void diminuiLotacao(Reserva reserva){
	int i = encontraVoo(reserva.id_voo, reserva.data);
	_voos[i].capacidade -= reserva.n_passageiros;
}


/* Funções reservas */

/*A função encontraReserva recebe como argumento uma string, que neste caso
será o ID de uma reserva, e devolve o Node que contém a reserva com o mesmo ID.
Caso a reserva não exista na lista, a função devolve NULL.*/
Node* encontraReserva(char IDreserva[]){

	Node *aux;

	for(aux = head; aux != NULL; aux = aux->proxima)
		if(strcmp(aux->reserva.id_reserva, IDreserva) == 0)
			return aux;
	return aux;  			/*se a função chegar a esta linha, retornará NULL*/
}


/*A função validaCodigoReserva recebe como argumento uma string, que neste caso
será o ID de uma reserva, e devolve TRUE se o ID for válido, e FALSE caso não
o seja. Para ser válido, o ID, precisa de ter no mínimo 10 carateres, podendo
estes ser apenas letras maiúsculas ou números.*/
int validaCodigoReserva(char IDreserva[]){

	int i, len;
	len = strlen(IDreserva);

	if(len < 10)
		return FALSE;

	for(i = 0; i < len; i++)
		if(!(IDreserva[i] >= 'A' && IDreserva[i] <= 'Z')
		&& !(IDreserva[i] >='0' && IDreserva[i] <= '9'))
			return FALSE;

	return TRUE;
}


/*A função validaAumentoLotacao recebe uma reserva como argumento, e devolve
TRUE caso o aumento da lotação do voo não exceda a capacidade do voo, e FALSE
caso o contrário aconteça.*/
int validaAumentoDaLotacao(Reserva reserva){
	int i = encontraVoo(reserva.id_voo, reserva.data);
	if(reserva.n_passageiros + _voos[i].lotacao > _voos[i].capacidade)
		return FALSE;
	return TRUE;
	
}


/*A função validaReserva, recebe como argumento uma reserva e devolve TRUE,
caso toda a informação relativa à reserva esteja dentro dos parâmetros
definidos, ou devolve FALSE caso alguma validação falhe. */
int validaReserva(Reserva reserva){

	if(!validaCodigoReserva(reserva.id_reserva)) 	/*tamanho e carateres*/
		printf("invalid reservation code\n");
	
	else if(encontraVoo(reserva.id_voo, reserva.data) == NAO_EXISTE)
		printf("%s: flight does not exist\n", reserva.id_voo); 	/*existência*/
																/*do voo*/
	
	else if(encontraReserva(reserva.id_reserva) != NULL) /*reserva já feita*/
		printf("%s: flight reservation already used\n", reserva.id_reserva);

	else if(!validaAumentoDaLotacao(reserva)) /*lotação excede a capacidade*/
		printf("too many reservations\n");
	
	else if(!validaData(reserva.data))	/*data no passado ou +1 ano no futuro*/
		printf("invalid date\n");

	else if(reserva.n_passageiros <= 0) 		/*número de passageiros*/
		printf("invalid passanger number\n");   	/*nula ou negativa*/
	
	else	
		return TRUE;
	return FALSE;
}


/*A função AdicionaAhLista recebe como argumento uma reserva e não retorna
nada. A função tem como objetivo adicionar uma reserva à lista das reservas,
por ordem lexicográfica. Para tal, aloca-se memória para um novo Node e
associa-se a reserva que se quer introduzir a esse mesmo Node. */
void AdicionaAhLista(Reserva reserva) {
	Node *aux, *anterior, *nova = (Node*) malloc(sizeof(Node));
	noMemoryNodes(nova);
	nova->reserva = reserva;

	if(head == NULL ||             /*caso em que a lista está vazia*/
	 strcmp(reserva.id_reserva, head->reserva.id_reserva) < 0){
		nova->proxima = head;
		head = nova;
	}
	else{                       
		anterior = head;
		for(aux = head; aux != NULL; aux = aux->proxima){
			if((strcmp(reserva.id_reserva, aux->reserva.id_reserva)) < 0){
				nova->proxima = aux;        /*caso em que introduz*/
				anterior->proxima = nova;	/*no meio da lista*/
				return;
			}
			anterior = aux;
		}

		nova->proxima = anterior->proxima;		/*caso em que se introduz*/
		anterior->proxima = nova;				/*no fim da lista*/
	}
}


/*A função listaReservas recebe uma string e uma data, que correspondem ao ID e
à data de partida de um voo. A função não devolve nada, mas tem como objetivo
mostrar ao utilizador todas as reservas feitas num voo na data dada.*/
void listaReservas(char IDvoo[], Data data){

	Node *aux = head;
	
   	while (aux != NULL) {
		if(strcmp(IDvoo, aux->reserva.id_voo) == 0 &&
		converteDataNum(data) == converteDataNum(aux->reserva.data))
			
			printf("%s %d\n", aux->reserva.id_reserva,
			 aux->reserva.n_passageiros);
        
		aux = aux->proxima;
	}

}


/*A função adicionaOuListaReservas nao recebe argumentos e não devolve nada,
pois conjuga todas as outras funções já definidas, e usa variáveis globais e o
input do utilizador como argumentos das funções que chama. O que a função faz
é, adicionar uma reserva, caso o utilizador, no input, introduza um ID de uma
reserva e o número de passageiros da reserva, para além do ID e da data do voo
ao qual se quer adicionar ou listar reservas. Caso, o utilizador apenas
introduza os dois últimos, a função lista as reservas feitas nesse mesmo voo e
data.*/
void adicionaOuListaReservas(){

	Reserva reserva;

	leProximaPalavra(reserva.id_voo);  /*leitura do código do voo(obrigatório)*/
	reserva.data = leData();			/*leitura da data do voo(obrigatório)*/

	if(getchar() == '\n'){	/*caso não haja mais intruções no input*/
		if (encontraVoo(reserva.id_voo, reserva.data) == NAO_EXISTE)
			printf("%s: flight does not exist\n", reserva.id_voo);
		
		else if(!validaData(reserva.data))
			printf("invalid date\n");

	  	else{
			listaReservas(reserva.id_voo, reserva.data);
		}
	}
	
	else{ /*adição da reserva*/
		reserva.id_reserva = leCodigoReserva();
		scanf("%d", &reserva.n_passageiros);
		leAteFimDeLinha();

		if(validaReserva(reserva) == TRUE){
			AdicionaAhLista(reserva);
			aumentaLotacaoVoo(reserva);
		}

		else
			free(reserva.id_reserva);     /*libertação da memória alocada*/
	}									  /*para ler o código de reserva*/										
}										


/*A função ExisteCodigo recebe uma string, que será um código, que poderá ser
tanto o ID de voo como um ID de Reserva. Caso o código não exista, nem no
array de voos, nem na lista simplesmente ligada das reservas, a função devolve
NAO_EXISTE.*/
int ExisteCodigo(char codigo[]){
	if(EncontraVoos(codigo) == NAO_EXISTE && encontraReserva(codigo) == NULL)
		return NAO_EXISTE;
	return !NAO_EXISTE; 
}


/*A função RemoveDaLista recebe um Node, que se pretende remover da lista das
reservas, removendo assim uma reserva do sistema. A função não devolve nada,
mas altera a lista das reservas e liberta a memória, anteriormente alocada para
o Node que se pretende eliminar.*/
void RemoveDaLista(Node *elimina){

	Node *anterior;
	if(head == elimina)
		head = head->proxima;
	else
		for(anterior = head; anterior != NULL; anterior = anterior->proxima)
			if(anterior->proxima == elimina)
				anterior->proxima = elimina->proxima;
			

	diminuiLotacao(elimina->reserva);
	free(elimina->reserva.id_reserva);  /*libertação da memória alocada para o*/
	free(elimina);						/*ID da reserva e para o próprio Node*/
										/*que contém a informação da reserva*/
}


/*A função RemoveReservasDumVoo recebe o ID de um voo como argumento e não 
retorna nada. A sua funcionalidade é remover todas as reservas feitas em voos,
independentes da data, com o ID dado pelo utilizador. Para tal, é preciso 
libertar a memória alocada para esse(s) Node(s) e os respetivos IDs de reserva*/
void RemoveReservasDumVoo(char IDvoo[]){	
    Node *temp, *anterior = NULL;

	temp = head;
    while (temp != NULL && strcmp(temp->reserva.id_voo, IDvoo) == 0){
        head = temp->proxima;							/*caso as reservas*/
														/*estejam no início*/
		free(temp->reserva.id_reserva);					
        free(temp);				/*libertação da memória alocada para o*/
        temp = head;			/*ID da reserva e para o próprio Node*/
    }							/*que contém a informação da reserva*/
 
    while (temp != NULL){
        while (temp != NULL && strcmp(temp->reserva.id_voo, IDvoo) != 0){
            anterior = temp;							/*caos as reservas*/
            temp = temp->proxima;						/*esteja no fim ou*/
        }												/*no meio*/

        if (temp == NULL)
            return;
        anterior->proxima = temp->proxima;
		free(temp->reserva.id_reserva);	/*libertação da memória alocada para o*/
        free(temp);						/*ID da reserva e para o próprio Node*/
        temp = anterior->proxima;		/*que contém a informação da reserva*/
    }	
}


/*A função RemoveVoos recebe um ID de um voo e não devolve nada, e remove todos
os voos com esse código do sistema. Para tal, cria-se um novo array com apenas
os códigos do array de voos, que não tenham o ID dado como argumento. Por fim
copia-se os valores do novo array, para o global "_voos", e altera-se a 
quantidade de voos do sistema (variável global). */
void RemoveVoos(char IDvoo[]){

	Voo temp[MAX_NUM_VOOS];
	int i, j = 0, count = 0;

	for(i = 0; i < _numVoos; i++){
		if(strcmp(_voos[i].id, IDvoo) != 0){
			count++;
			temp[j++] = _voos[i];
			atualizaVoosAeroporto(_voos[i]);
		}
	}

	_numVoos = count;
	for(i = 0; i < _numVoos; i++)			/*copia-se o novo array*/
		_voos[i] =  temp[i];				/*para o global*/
}


/*A função apagaReservas não recebe nada pois conjuga as funções anteriormente
definidas, e utiliza variáveis globais e a leitura do input do utilizador para
fazer remoção quer de voos 	quer de reservas.*/
void apagaReservas(){
	
	char *codigo = leCodigoReserva();

	if(ExisteCodigo(codigo) == NAO_EXISTE){
		printf("not found\n");
	}

	else if(validaCodigoReserva(codigo)){
		RemoveDaLista(encontraReserva(codigo));
	}

	else{
		RemoveReservasDumVoo(codigo);
		RemoveVoos(codigo);
	}		

	free(codigo);
}


/*A função main funciona como controlador, ou seja, define que determinadas
funções têm de ser corridas pelo programa dependendo do input do utilizador.
Atraves de loop switch é possível a main distinguir cada comando pelo seu
carater.*/
int main() {
	int c;

	while ((c = getchar()) != EOF) {
		switch (c) {
		case 'q':
			EliminaLista();
			return 0;
		case 'a': adicionaAeroporto();
			break;
		case 'l': listaAeroportos();
			break;
		case 'v': adicionaListaVoos();
			break;
		case 'p': listaVoosPartida();
			break;
		case 'c': listaVoosChegada();
			break;
		case 't': alteraData();
			break;
		case 'r': adicionaOuListaReservas();
			break;
		case 'e': apagaReservas();
			break; 
		default: printf("Invalid comand: %c\n", c);
		}
	}

	return 0;
}