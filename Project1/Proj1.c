#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define PAIS_MAX 31                   /* Numero maximo de carateres de um pais*/
#define CIDADE_MAX 51               /* Numero maximo de carateres de um cidade*/
#define AEROPORTOS_MAX 40            /* Numero maximo de aeroportos no sistema*/
#define PASSAGEIROS_MAX 100            /* Numero maximo de passageiros por voo*/
#define PASSAGEIROS_MIN 10             /* Numero minimo de passageiros por voo*/
#define TEMPO_VOO_MAX 12                 /* Numero maximo da duracao de um voo*/
#define VOOS_MAX 30000                     /* Numero maximo de voos no sistema*/
#define ID_MAX 4                        /* Numero maximo de carateres de um ID*/
#define CODIGO_MAX 7         /* Numero maximo de carateres de um codigo de voo*/
#define DEZEMBRO 12                                       /* Ultimo mes do ano*/
#define Horas_por_Dia 24                            /* Numero de horas por dia*/
#define Minutos_por_Hora 60                      /* Numero de minutos por hora*/


typedef struct entrada{
   char ID[ID_MAX];
   char pais[PAIS_MAX];
   char cidade[CIDADE_MAX];
   int voos;
} entrada;

typedef struct data{
   int dia;
   int mes;
   int ano;
} data;

typedef struct tempo{
   int horas;
   int minutos;
} tempo;

typedef struct voo{
   char codigo[CODIGO_MAX];
   char IDpartida[ID_MAX];
   char IDchegada[ID_MAX];
   data DATApartida;
   tempo HORApartida;
   tempo duracao;
   int capacidade;
} voo;



/*-----------------------------VARIAVEIS GLOBAIS------------------------------*/


int n_voos = 0;                  /*Inicializa o numero de voos do sistema a 0 */
int n_aeroportos = 0;      /*Inicializa o numeor de aeroportos do sistema a 0 */

entrada sistema[AEROPORTOS_MAX];      /*Inicializa o array sistema, que guarda*/
                                                   /*cada aeroporto adicionado*/
voo Voos_sistema[VOOS_MAX];      /*Inicializa o array Voos_sistema, que guarda*/
                                                         /*cada voo adicionado*/
data Presente;           /*Inicializa a data Presente, que guardara a data que*/
                                                        /*o utilizador indicar*/

int dias_do_mes[] = {31, 28 ,31 ,30 ,31, 30, 31, 31, 30, 31, 30, 31};     
                                       /*Ultimo dia de cada mes por inidice*/


/*---------------------------------AUXILIARES---------------------------------*/
/*A funcao data_int, recebe um argumento do tipo data, e devolve um inteiro.
Esse inteiro corresponde a passagem da data do tipo "01-01-2022" para
"20220101", de forma a realizar comparacoes entre datas mais facilmente.*/
int data_int(data Data){

   return (Data.ano * 10000 + Data.mes * 100 + Data.dia);
}

/*A funcao tempo_int, recebe um argumento do tipo tempo, e devolve um inteiro.
Esse inteiro corresponde a passagem do tempo em horas e minutos para apenas
minutos, de forma a realizar comparacoes entre tempo("horas") diferentes mais
facilmente.*/
int tempo_int(tempo Tempo){

   return (Tempo.horas * 60 + Tempo.minutos);
}

/*A funcao incrementa_dia, recebe um argumento do tipo data, e devolve um data.
A data que eh devolvida corresponde a data do dia seguinte ao dia dado.
Para tal, guarda-se a data dada numa variavel AUX, cujo dia sera incrementado
por um. De seguida verifica-se se o valor do dia obtido eh superior ao ultimo
dia do mes da data dada no argumento. Caso o seja, (verificao feita no primeiro
if), muda-se o dia de AUX para 1, pois estara no inicio de outro mes, e aumenta
se o mes, pois passou para o seguinte. Por fim eh necessario fazer a mesma
verificacao, mas para o caso em que o mes da data dada eh dezembro ( = 12 ),
e como tal, caso o mes aumente eh esta incrementacao for superior ao ultimo mes,
tambem o ano da data AUX eh aumentado.*/
data incrementa_dia(data DATA){
   
   data AUX;
   AUX = DATA;
   AUX.dia++;

   if (AUX.dia > dias_do_mes[AUX.mes - 1]){
      AUX.dia = 1;
      AUX.mes++;

      if (AUX.mes > DEZEMBRO){
         AUX.mes = 1;
         AUX.ano++;
      }
   }
    
   return AUX;
}

/*----------------------------------COMANDO A---------------------------------*/
/*A funcao adiciona_aeroporto, recebe como argumento, um aeroporto do tipo
entrada, eh devolve um inteiro, que servira apenas para parar a funcao. O que a
funcao faz em concreto, eh adicionar um aeroporto dado pelo utilizador ao arry
global sistema. Antes de adicionar o argumento ao sistema verifica se, se o
mesmo esta de acordo com os parametros pedidos. Caso o argumento aeroporto passe
todas as verificoes, ou seja, nenhuma das condicoes if foi verdadeira, o
aeroporto eh entao, adicionado ao sistema, no indice n_aeroportos (variavel
global que guarda a quantidade de aeroportos), que sera incrementada depois do
aeroporto ja esta no final do array sistema. O utilizador sempre que usa o
comando "a", vera uma mensagem dada pelo printf, que caso o aeroporto seja
adicionado, sera "airport: <ID do aeroporto adicionado>.*/
int adiciona_aeroporto(entrada aeroporto){

   int  i1, i2;

   for (i1 = 0; i1 < ID_MAX; i1++){          /*Verificacao do tamanho do ID*/
      if (islower(aeroporto.ID[i1])){              
         printf("%s", "invalid airport ID\n");     
         return 0;                                      
      }
   }

   if ((n_aeroportos + 1) > AEROPORTOS_MAX){        /*Verifica se a adicao*/
      printf("%s", "too many airports\n");         /*ultrapassa o limite*/      
      return 0;                                          
   }

   for (i2 = 0; i2 < n_aeroportos; i2++){            /*Verifica se o aeroporto*/ 
      if(strcmp(aeroporto.ID,sistema[i2].ID) == 0){          /*ja nao existe*/ 
         printf("%s", "duplicate airport\n");
         return 0;
      }
   }

   sistema[n_aeroportos] = aeroporto;                  /*Adicao do aeroporto*/
   printf("airport %s\n", aeroporto.ID);               /*ao array sistema*/  
                                                         
   n_aeroportos++;        /*Aumento do numero de*/
   return 0;              /*aeroportos do sistema*/
}


/*-----------------------------------COMANDO L--------------------------------*/
/*A funcao lista_do_utilizador, nao recebe argumentos e tambem nao devolve nada.
O que a funcao faz, eh mostrar ao utilizador, atraves do printf, os dados de
cada aerporto do sistema, atraves da leitura de cada ID, dado pelo utilizador.
Antes do listar os aeroportos e necessario verificar se estes existem no
sistema, gerando uma mensagem de erro, caso nao sejam.*/
void lista_do_utilizador(){
    
   int j, letra = 1;
   char ID[ID_MAX];

   while(letra != '\n'){                      /*Le os IDs ate ao fim da linha,*/
      scanf("%s", ID);                          /*ou seja, ate ao carater "\n"*/
      for(j = 0; j < n_aeroportos; j++){
         if(strcmp(ID, sistema[j].ID) == 0){
               printf("%s %s %s %d\n", sistema[j].ID,
               sistema[j].cidade, sistema[j].pais, sistema[j].voos);
               break;
            }
         else if(j == (n_aeroportos - 1))                
            printf("%s: no such airport ID\n", ID);      
      }                                                 

      letra = getchar();
   }
}        

/*A funcao lista_sistema, nao recebe argumentos nem devolve nada. O que funcao
faz em concreto, eh mostrar ao utilizador o ID, cidade, pais e nº de voos,
associados a cada aeroporto do sistema, sendo que estas informacoes aparecem por
aeroporto, um por linha, e ordenados alfabeticamente pelo ID.*/
void lista_sistema(){

   entrada aux;
   int i, j;

   for(i = 0; i < (n_aeroportos - 1); i++)
      for(j = i + 1; j < n_aeroportos; j++){
         if(strcmp(sistema[i].ID,sistema[j].ID) > 0){
            aux = sistema[i];
            sistema[i] = sistema[j];
            sistema[j] = aux;
         }
      }

   for(i = 0; i < n_aeroportos; i++) 
      printf("%s %s %s %d\n", sistema[i].ID, sistema[i].cidade,
      sistema[i].pais, sistema[i].voos);

}                    /*Print das informacoes de cada aeroporto ja ordenadas*/


/*---------------------------------COMANDO V----------------------------------*/
/*A funcao adiciona_voo, recebe como argumento um Voo do tipo voo e devolve um
inteiro que serve apenas para parar a funcao caso um erro seja encontrado.
Tal como a funcao adiciona_aeroporto, esta funcao verifica os parametros do voo
dado pelo utilizador. Caso nenhuma das condicoes if, que verificam estes
parametros, se verifique o Voo eh adicionado ao array Voos_sistema na posicao
de indice n_voos, e de seguida esta variavel que guarda a quantidade de voos,
eh aumentado. E o aroporto, cujo ID, se encontra no ID da partida do voo, tem o
seu numero de voos tambem incrementado.*/
int adiciona_voo(voo Voo){

   int tamanho_codigo, i;
   tamanho_codigo = strlen(Voo.codigo);

   if(tamanho_codigo < 3 || tamanho_codigo > 6){     /*Verifica o tamanho*/
      printf("invalid flight code\n");               /*do codigo de Voo*/
      return 0;
   }


   for(i = 0; i < 2; i++)                      /*Verifica se os dois primeiros*/
      if (islower(Voo.codigo[i])){               /*carateres letras maiusculas*/
         printf("invalid flight code\n");
         return 0;
      }                                               


   if(Voo.codigo[2] < '1' || Voo.codigo[2] > '9'){    /*Verifica se o terceiro*/
      printf("invalid flight code\n");      /*carater eh um numero entre 1 e 9*/
      return 0;                                                  
   }


   for(i = 3; i < tamanho_codigo; i++)
      if(Voo.codigo[i] < '0' || Voo.codigo[i] > '9'){     /*Verifica se os*/
         printf("invalid flight code\n");            /*seguintes carateres sao*/
         return 0;                                   /*numeros entre 0 e 9*/
      }


   if((n_voos + 1) > VOOS_MAX){              /*Verifica se o limite*/
      printf("too many flights\n");          /*de voos eh excedido*/       
      return 0;
   }
   
   for(i = 0; i < n_voos; i++){       /*Verifica se o voo adicionado ja existe*/

      if(strcmp(Voo.codigo, Voos_sistema[i].codigo) == 0 &&
      (data_int(Voo.DATApartida) - data_int(Voos_sistema[i].DATApartida)) == 0)
      {
         printf("flight already exists\n");
         return 0;
      }
   }
   
   for (i = 0; i < n_aeroportos; i++){              
      if(strcmp(Voo.IDpartida, sistema[i].ID) != 0 && i == (n_aeroportos - 1)){
         printf("%s: no such airport ID\n", Voo.IDpartida);
         return 0;                                       /*Verifica se o ID de*/
      }                                                  /*partida eh valido*/
      else if (strcmp(Voo.IDpartida, sistema[i].ID) == 0)
         break;
   
   }

   for(i = 0; i < n_aeroportos; i++){
      if(strcmp(Voo.IDchegada, sistema[i].ID) != 0 && i == (n_aeroportos - 1)){
         printf("%s: no such airport ID\n", Voo.IDchegada);
         return 0;                                       /*Verifica se o ID de*/
      }                                                  /*partida eh valido*/
      else if (strcmp(Voo.IDchegada, sistema[i].ID) == 0)
         break;
   }
   

   if((data_int(Voo.DATApartida) - data_int(Presente)) > 10000 ||   
    (data_int(Voo.DATApartida) - data_int(Presente)) < 0){
      printf("invalid date\n");                        /*Verifica se a data de*/
      return 0;                                     /*partida do Voo eh valida*/
   }                                                             

   if(tempo_int(Voo.duracao) > (TEMPO_VOO_MAX * 60)){     /*Verifica se a*/
      printf("invalid duration\n");                      /*duracao do Voo */  
      return 0;                                       /*excede o tempo limite.*/
   }                                                           

   if(Voo.capacidade < PASSAGEIROS_MIN || Voo.capacidade > PASSAGEIROS_MAX){
      printf("invalid capacity\n");              /*Verifica se a capacidade do*/
      return 0;                                      /*Voo nao excede o limite*/
   }
   

   Voos_sistema[n_voos] = Voo;                  /*Adicao do voo ao sistema*/
   n_voos++;                                    /*incrementacao do nº de voos.*/
   
   for(i = 0; i < n_aeroportos; i++) 
      if(strcmp(sistema[i].ID,Voo.IDpartida) == 0)      
         sistema[i].voos++;                /*Aumento do numero de voos em cada*/
                                           /*aeroporto do sistema que contenha*/
   return 0;                             /* o ID de partida do Voo adicionado.*/
}
/*A funcao lista_voos nao recebe argumentos nem devolve nada. O que a funcao faz
eh mostrar ao utilizador certas informacoes sobre os voos do sistema, sendo que
cada conjunto de informacao associada a um aeroporto aparece por linha.*/
void lista_voos(){

   int i;
   for(i = 0; i < n_voos; i++)
      printf("%.6s %.3s %.3s %02d-%02d-%04d %02d:%02d\n",
       Voos_sistema[i].codigo, Voos_sistema[i].IDpartida, 
       Voos_sistema[i].IDchegada, Voos_sistema[i].DATApartida.dia,
       Voos_sistema[i].DATApartida.mes, Voos_sistema[i].DATApartida.ano,
       Voos_sistema[i].HORApartida.horas, Voos_sistema[i].HORApartida.minutos);
}


/*--------------------------------COMANDO P-----------------------------------*/
/*A funcao ordena_voos_partida recebe um array auxiliar do tipo voo, que contem
n_voos_ID, sendo este ultimo tambem fornecido como argumento a funcao. A funcao
ordena os voos por ordem de data de partida, do que ocorrera mais proximamente
ao que partira a mais tempo.*/
void ordena_voos_partida(voo auxiliar[], int n_voos_ID){

   int i, j;
   voo guarda;

   for(i = 0; i < (n_voos_ID - 1); i++)
      for(j = i + 1; j < n_voos_ID; j++){
         
         if( (data_int(auxiliar[i].DATApartida) -
          data_int(auxiliar[j].DATApartida)) > 0){

            guarda = auxiliar[i];             
            auxiliar[i] = auxiliar[j];
            auxiliar[j] = guarda;
         }
        
   

         else if((data_int(auxiliar[i].DATApartida) -
          data_int(auxiliar[j].DATApartida)) == 0 &&
         (tempo_int(auxiliar[i].HORApartida) -
          tempo_int(auxiliar[j].HORApartida)) > 0){
          
            guarda = auxiliar[i];
            auxiliar[i] = auxiliar[j];
            auxiliar[j] = guarda;
         }
      }
}

/*A funcao partidas_aeroporto, recebe como argumento uma string que representa
um ID, e nao devolve nada. A funcao tem como objetivo listar, ordenadamente,
os voos que tem partida no aeroporto com o ID dado no argumento. Antes de se
listar os voos, a funcao verifica se o aeroporto com o ID dado existe no
sistema. A ordenacao dos voos eh feita atraves da funcao ja definida,
ordena_voos_partidas.*/
void partidas_aeroporto(char ID[]){

   int i, j, n_voos_ID = 0;
   voo auxiliar[AEROPORTOS_MAX] = {0};

   for(i = 0; i < n_aeroportos; i++){    /*Verifica se o aeroporto com o ID
                                          dado existe no sistema*/
      if(strcmp(ID, sistema[i].ID) != 0 && i == (n_aeroportos - 1))
         printf("%s: no such airport ID\n", ID);

      else if (strcmp(ID, sistema[i].ID) == 0)
         break;
   }

   for(i = 0; i < n_voos; i++)            /*Filtra de todos voos do sistema
                                          os que tem partida no aeroporto ID*/
      if(strcmp(Voos_sistema[i].IDpartida, ID) == 0){
         auxiliar[n_voos_ID] = Voos_sistema[i];
         n_voos_ID++;
      }

   ordena_voos_partida(auxiliar, n_voos_ID);    /*ordenacao dos voos com
                                              partida no aeroporto com o ID*/
   for(j = 0; j < n_voos_ID; j++){
      printf("%s %s %02d-%02d-%04d %02d:%02d\n", auxiliar[j].codigo,
      auxiliar[j].IDchegada, auxiliar[j].DATApartida.dia,
      auxiliar[j].DATApartida.mes, auxiliar[j].DATApartida.ano,
      auxiliar[j].HORApartida.horas, auxiliar[j].HORApartida.minutos);
   }

}


/*----------------------------------COMANDO T---------------------------------*/
/*A funcao verifica_data, recebe como argumento uma Data do tipo data, e 
devolve um inteiro, que sera 1, caso a data seja valida, e 0 caso seja invalida,
tendo em conta que 1 tera valor booleano, posteriormente, de True, e 0 tera de
False.*/
int verifica_data(data DATA){

   if((data_int(DATA) - data_int(Presente)) > 10000 ||
    (data_int(DATA) - data_int(Presente)) <= 0)
      return 0;

   return 1;
}

/*----------------------------------COMANDO C---------------------------------*/
/*A funcao data_chegada recebe uma array auxiliar de voos, e um inteiro que 
guarda o numero de voos do array auxiliar, e nao devolve nada. A funcao altera
o data de partida de cada voo, para a sua data de chegada. Faz a soma da duracao
do voo a data de partida, com auxilio de funcoes ja definidas.*/
void data_chegada(voo auxiliar[], int n_voos_ID){

   data DATAchegada;
   tempo HORAchegada;
   int val, i;

   for(i = 0; i < n_voos_ID; i++){
      DATAchegada = auxiliar[i].DATApartida;
      val = tempo_int(auxiliar[i].HORApartida) + tempo_int(auxiliar[i].duracao);

      if((val / Minutos_por_Hora) >= Horas_por_Dia){
         HORAchegada.horas = (val / Minutos_por_Hora) - Horas_por_Dia;
         DATAchegada = incrementa_dia(DATAchegada);
        
      }
      
      else
         HORAchegada.horas = val / Minutos_por_Hora;    

      HORAchegada.minutos = val % Minutos_por_Hora;

      auxiliar[i].DATApartida = DATAchegada;
      auxiliar[i].HORApartida = HORAchegada;

   }
}

/*A funcao chegadas_aeroporto recebe um ID de um aeroporto e nao devolve nada. 
A funcao tem como objetivo listar todos os voos com chegada no aeroporto com
o respetivo ID, ordenadas. Para tal, eh primeiro necessario verificar se o ID
existe no sistema. Depois atraves da funcao data_chegada, altera as datas de
partida de cada voo para a respetiva data de chegada. De seguida, como cada
data de chegada esta na na posicao da data de partida de um voo, basta correr
a funcao ordena_voos_partida com a array auxiliar.*/
void chegadas_aeroporto(char ID[]){
   

   int i, j, n_voos_ID = 0;
   voo auxiliar[AEROPORTOS_MAX] = {0};

   for(i = 0; i < n_aeroportos; i++){        /*Verifica se o aeroporto ID
                                             existe no sistema*/
      if(strcmp(ID, sistema[i].ID) != 0 && i == (n_aeroportos - 1))
         printf("%s: no such airport ID\n", ID);      

      else if (strcmp(ID, sistema[i].ID) == 0)
         break;

   }      

   for(i = 0; i < n_voos; i++){               /*Criacao do array auxiliar com os
                                   voos com chegada no aeroporto com o ID dado*/
      if(strcmp(Voos_sistema[i].IDchegada, ID) == 0){
         auxiliar[n_voos_ID] = Voos_sistema[i];
         n_voos_ID++;
      }
   }

   data_chegada(auxiliar, n_voos_ID);           /*Muda a data partida para
                                                a respetiva data de chegada*/
   
   ordena_voos_partida(auxiliar, n_voos_ID);    /*Ordena os voos por ordem
                                                   da data de chegada*/

   for(j = 0; j < n_voos_ID; j++){
      printf("%s %s %02d-%02d-%04d %02d:%02d\n", auxiliar[j].codigo,
      auxiliar[j].IDpartida, auxiliar[j].DATApartida.dia,
      auxiliar[j].DATApartida.mes, auxiliar[j].DATApartida.ano,
      auxiliar[j].HORApartida.horas, auxiliar[j].HORApartida.minutos);
   }

} 


/*------------------------------------MAIN------------------------------------*/
/*A funcao main funciona como controlador, ou seja, define que determinadas
funcoes tem de ser corridas pelo programa dependendo do input do utilizador.
Para alem disso, tambem eh esta funcao que le os diferentes inputs do
utilizador. Atraves de loop switch eh possivel a main distinguir cada comando
pelo seu carater.*/
int main(){

   int comando = 0, proxima;
   char ID[ID_MAX];
   entrada aeroporto;
   voo Voo;
   data Nova_data;
   
   aeroporto.voos = 0;
   Presente.dia = 1;
   Presente.mes =  1;
   Presente.ano = 2022;



   while(comando != 'q'){

      switch(comando = getchar()){
            
            case 'a':

               scanf("%s %s %[^\n]", aeroporto.ID, aeroporto.pais,
               aeroporto.cidade);                     /*Le a cidade ate ao*/
               adiciona_aeroporto(aeroporto);           /*final da linha*/
               break;

            case 'l':

               if((proxima = getchar()) != '\n')   /*Deteta que comando deve*/
                  lista_do_utilizador();        /*ser chamado, se so 'l', ou*/
                                                /*l com indeterminados IDs*/
               else lista_sistema();

               break;

            case 'v':               
                                             /*Deteta que comando deve*/
                                             /*ser chamado, se so 'v', ou*/
               if(getchar() != '\n'){           /*v seguido de um voo*/
                  scanf("%s %s %s %d-%d-%d %d:%d %d:%d %d",
                   Voo.codigo, Voo.IDpartida, Voo.IDchegada,
                   &Voo.DATApartida.dia, &Voo.DATApartida.mes,
                   &Voo.DATApartida.ano,
                   &Voo.HORApartida.horas, &Voo.HORApartida.minutos,
                   &Voo.duracao.horas, &Voo.duracao.minutos, &Voo.capacidade );
                  adiciona_voo(Voo);
               }

               else lista_voos();

               break;

            case 'p':

               scanf("%s", ID);
               partidas_aeroporto(ID);
               break;

            case 'c':

               scanf("%s", ID);
               chegadas_aeroporto(ID);
               
               break;

            case 't':

               scanf("%d-%d-%d", &Nova_data.dia, &Nova_data.mes,
                &Nova_data.ano);
               if(verifica_data(Nova_data)){          /*Verifica se a data eh*/
                                                      /*para qual se pretende*/
                  Presente = Nova_data;                     /*mudar eh valida*/
                  printf("%02d-%02d-%04d\n", Presente.dia, Presente.mes,
                   Presente.ano);
               }
               else
                  printf("invalid date\n");

               break;
      }
   }

   return 0;
}