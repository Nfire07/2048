/*
Nicol� Mele 3AIN 
2048 in c++

controlli: 
[w] manda tutte le caselle in alto
[a] manda tutte le caselle a sinistra
[s] manda tutte le caselle in basso
[d] manda tutte le caselle a destra

obiettivo:
riuscire ad unificare più numeri possibili per ottenere il numero 2048 e far terminare il gioco in vittoria

condizioni di perdità:
se il giocatore riempie la tavola di gioco con tutti numeri e non ci sono più zeri a disposizione allora il gioco termina in sconfitta

ad ogni raggruppamento il giocatore guadagna 10 punti
il punteggio è visualizzato alla fine della partita
*/
#include <iostream>
#include <iomanip>
#include <unistd.h>
#include <conio.h>
#include <ctime>
#include <cstdlib>
#include <clocale>
#include <cstring>
#include <cctype>
#define DIM 5
using std::cout;
using std::endl;


typedef struct{
        char data[20+1];         // indica la data di gioco
        unsigned punteggio;      // indica il punteggio conseguito nella partita
        char letteraRisultato;   // è formato da una lettera che può essere o V o S    
}Risultati;


typedef enum {
	BLACK = 0,
	RED = 1,
	GREEN = 2,
	YELLOW = 3,
	BLUE = 4,
	MAGENTA = 5,
	CYAN = 6,
	WHITE = 7,
	DEFAULTCOLOR = 9
} COLORS;

void textbackground(short color) {
	if(color>=0 && color<=DEFAULTCOLOR)
		printf("\033[0;%im", 40+color); //CODICE ANSI PER COLORARE (è in grado di usare solo 8 colori diversi)
}

void textcolor(short color) {
	if(color>=0 && color<=DEFAULTCOLOR)
		printf("\033[%im", 30+color);
}

void textcolorRGB(short r, short g, short b) {
	cout << "\033[38;2;" << r << ";" << g << ";" << b << "m"; //CODICE ANSI RGB (è in grado di utilizzare circa 256 colorazioni diverse per 3 variabili)
}

int modificaColore(int table[][DIM],size_t r,size_t c){
	if(table[r][c]==0){
		textcolorRGB(12,12,12);
		return 0;
	}
	if(table[r][c]==2){
		textcolorRGB(102,0,0);
		return 0;
	}
	if(table[r][c]==4){
		textcolorRGB(153,76,0);
		return 0;
	}
	if(table[r][c]==8){
		textcolorRGB(153,153,0);
		return 0;
	}
	if(table[r][c]==16){
		textcolorRGB(102,204,0);
		return 0;
	}
	if(table[r][c]==32){
		textcolorRGB(0,255,0);
		return 0;
	}
	if(table[r][c]==64){
		textcolorRGB(51,255,153);
		return 0;
	}
	if(table[r][c]==128){
		textcolorRGB(102,255,255);
		return 0;
	}
	if(table[r][c]==256){
		textcolorRGB(153,204,255);
		return 0;
	}
	if(table[r][c]==512){
		textcolorRGB(204,204,255);
		return 0;
	}
	if(table[r][c]==1024){
		textcolorRGB(51,51,255);
		return 0;
	}
	return 0;
}

void aggiornaTable(int table[][DIM]){
	for(size_t r=0;r<DIM;r++){
		if(r==0)
			cout<<"    ----------------------------"<<endl;// riga superiore
		for(size_t c=0;c<DIM;c++){
			if(c==0){
				cout<<std::setw(5)<<"|";// riga laterale sinistra
			}
			if(c!=0){
				modificaColore(table,r,c);
				cout<<std::setw(5)<<table[r][c];
				textcolor(DEFAULTCOLOR);
			}
			else{
				modificaColore(table,r,c);
				cout<<std::setw(5)<<table[r][c];
				textcolor(DEFAULTCOLOR);	
			}
			if(c==DIM-1){
				cout<<" |";//riga laterale destra
			}
		}
		if(r==DIM-1){
			cout<<endl<<"    ----------------------------"<<endl; //riga inferiore
		}
		cout<<endl;
	}
	
}

void swapf(int *a,int *b){
	int temp;
	temp=*a;
	*a=*b;
	*b=temp;
}

void inizializzazione(int table[][DIM]){
	for(size_t r=0;r<DIM;r++)
		for(size_t c=0;c<DIM;c++)
			table[r][c]=0;		// inizializza la tabella con zeri(colorati di nero che danno l'illusione che la tabella sia vuota
			
	for(size_t r=0;r<DIM;r++)
		for(size_t c=0;c<DIM;c++)
			if(rand()%10==0 && table[r][c]==0)
				(rand()%3==0) ?	table[r][c]=2 : table[r][c]=4;// vengono generati i primi numeri casuali
}

void modificaTable(int table[][DIM],char tasto,unsigned &score){
	switch (toupper(tasto)){
		case 'W':
			for(size_t r=1;r<DIM;r++){
				for(size_t c=0;c<DIM;c++){
					if(table[r][c]!=0){//controlla se la casella è 0
						if(table[r-1][c]==0){ // controlla se la casella superiore a quella controllata precedentemente è 0
							int temp=r;// è necessaria una variabile intera per poter controllare gli indici negativi !!(per vedere se il puntatore è ancora in una casella della matrice)
							while(table[temp-1][c]==0 && (temp-1)>=0){
								swapf(&table[temp][c],&table[temp-1][c]);	
								temp--;// decrementa per scorrere la colonna e per far spostare continuamente il numero
							}			
						}
					}
				}
			}
			for(size_t r=1;r<DIM;r++){
				for(size_t c=0;c<DIM;c++){
					if(table[r][c]!=0 && table[r-1][c]==table[r][c]){
						table[r-1][c] *= 2; //numero viene sommato con l'altro numero
						table[r][c]=0;//mette 0 nella casella prima
						score+=10;//incremento di 10 del punteggio
					}
				}
			}
						
		break;
		case 'A':
			for(size_t r=0;r<DIM;r++){
				for(size_t c=1;c<DIM;c++){
					if(table[r][c]!=0){
						if(table[r][c-1]==0){
							int temp=c;// si utilizza una variabile temporanea per evitare che r del ciclo iniziale cambi di valore
							while(table[r][temp-1]==0 && (temp-1)>=0){
								swapf(&table[r][temp],&table[r][temp-1]);	
								temp--;
							}			
						}
					}
				}
			}
			for(size_t r=0;r<DIM;r++){
				for(size_t c=1;c<DIM;c++){
					if(table[r][c]!=0 && table[r][c-1]==table[r][c]){
						table[r][c-1] *= 2;
						table[r][c] = 0;
						score+=10;
					}
				}
			}
			
		break;
		case 'S':	
			for(size_t r=0;r<DIM;r++){
				for(size_t c=0;c<DIM;c++){
					if(table[r][c]!=0){
						if(r+1<DIM){//serve per controllare se ci si trova fuori dalla scacchiera nel contare le righe
							if(table[r+1][c]==0){
								int temp=r; // si utilizza una variabile temporanea per evitare che r del ciclo iniziale cambi di valore
								while(table[temp+1][c]==0 && (temp+1)<DIM){
									swapf(&table[temp+1][c],&table[temp][c]);	
									temp++;
								}			
							}
						}
					}
				}
			}
			for(size_t r=0;r<DIM;r++){
				for(size_t c=0;c<DIM;c++){
					if(table[r][c]!=0 && table[r+1][c]==table[r][c]){
						table[r+1][c] *= 2;
						table[r][c] = 0;
						score+=10;
					}
				}
			}
			
		break;
		case 'D':
			for(size_t r=0;r<DIM;r++){
				for(size_t c=0;c<DIM;c++){
					if(table[r][c]!=0){
						if(c+1<DIM){
							if(table[r][c+1]==0){
								int temp=c;
								while(table[r][temp+1]==0 && (temp+1)<DIM){
									swapf(&table[r][temp],&table[r][temp+1]);	
									temp++;
								}
							}	
						}			
					}
				}
			}
			for(size_t r=0;r<DIM;r++){
				for(size_t c=0;c<DIM;c++){
					if(table[r][c]!=0 && table[r][c+1]==table[r][c]){
						table[r][c+1] *= 2;
						table[r][c] = 0;
						score+=10;
					}
				}
			}
			
		break;
	}
	
	
	
	
}

void randomGeneration(int table[][DIM]){
	for(size_t r=0;r<DIM;r++)
		for(size_t c=0;c<DIM;c++)
			if(rand()%12==0 && table[r][c]==0)
				(rand()%3==0) ?	table[r][c]=4 : table[r][c]=2;// una possibilità su 4 di avere una casella con un numero 2	
}

bool controlloTable(int table[][DIM]){
	for(size_t r=0;r<DIM;r++){
		for(size_t c=0;c<DIM;c++){
			if(table[r][c]==0){//se ci sono ancora degli zeri nella tabella ritorna vero e fa continuare il gioco
				return true;
			}
		}
	}
	
	return false;
}

bool controlloVittoria(int table[][DIM]){
	for(size_t r=0;r<DIM;r++)
		for(size_t c=0;c<DIM;c++)
			if(table[r][c]==2048)
				return false;
	return true;			
	
}

void generaData(Risultati &risultato,tm* dataInfo){
	char giorno[3+1];
	char mese[3+1];
	char anno[5+1];
	char ore[4+1];
	char minuti[3+1];
	char secondi[2+1];
	
	sprintf(giorno,"%d/",dataInfo->tm_mday);
	sprintf(mese,"%d/",dataInfo->tm_mon+1);
	sprintf(anno,"%d",dataInfo->tm_year+1900);
	
	sprintf(ore," %d:",dataInfo->tm_hour);
	sprintf(minuti,"%d:",dataInfo->tm_min);
	sprintf(secondi,"%d",dataInfo->tm_sec);
	
	giorno[strlen(giorno)]='\0';
	mese[strlen(mese)]='\0';
	anno[strlen(anno)]='\0';
	ore[strlen(ore)]='\0';
	minuti[strlen(minuti)]='\0';
	secondi[strlen(secondi)]='\0';
	
	if(strlen(giorno)==2){
		memmove(giorno+1,giorno,strlen(giorno)+1);
		giorno[0]='0';
	}
	if(strlen(mese)==2){
		memmove(mese+1,mese,strlen(mese));
		mese[0]='0';
	}
	if(strlen(ore)==2){
		memmove(ore+1,ore,strlen(ore));
		ore[1]='0';
		
	}
	if(strlen(minuti)==2){
		memmove(minuti+1,minuti,strlen(minuti));
		minuti[0]='0';
	}
	if(strlen(secondi)==3){
		memmove(secondi+1,secondi,strlen(secondi));
		secondi[0]='0';
		
	}

	char temp[20+1]={};
	strcat(temp,giorno);
	strcat(temp,mese);
	strcat(temp,anno);
	strcat(temp,ore);
	strcat(temp,minuti);
	strcat(temp,secondi);
	
	strcpy(risultato.data,temp);
	risultato.data[strlen(risultato.data)]='\0';
}

void aggiornaPunteggi(const char* nomeFile,Risultati risultato){
	FILE* fp = fopen(nomeFile,"a+b");
	
	if(fp!=NULL){
		fwrite(&risultato,sizeof(risultato),1,fp);	// scrive la struttura risultato quindi la data di oggi compresa di orario, il punteggio e il risultato sotto forma di carattere
		fclose(fp);	
	}
	else{
		perror("\n");	
	}
}

void visualizzaPunteggi(const char* nomeFile){
	FILE* fp = fopen(nomeFile,"rb");
	if(fp!=NULL){
		Risultati risultato;
		while(fread(&risultato,sizeof(risultato),1,fp)==1){		// se richiesto dall'utente legge il file binario e lo stampa a video
			cout<<"Data:	"<<risultato.data<<"		Punteggio: "<<risultato.punteggio<<" Risultato: "<<risultato.letteraRisultato<<endl;
		}
		fclose(fp);	
	}
	else{
		perror("\n");	
	}
}

void resetFile(const char* nomeFile){
	FILE* fp = fopen(nomeFile,"wb");
	if(fp!=NULL){
		fclose(fp);
	}
	else{
		perror("");
	}
}


int main(void){
	setlocale(LC_ALL," ");
	srand(time(NULL));
	system(" ");
	const char* filePunteggi = "Score.bin"; // nome del file 
	int table[DIM][DIM];
	char scelta;
	char tasto;
	Risultati risultato;
	time_t data; // gestione della data dei punteggi
	tm *dataInfo;
	risultato.punteggio=0;
	inizializzazione(table);

	//resetFile(filePunteggi); // da utilizzare per resettare il file dei punteggi
	cout<<endl<<endl<<std::setw(14)<<"____"<<"     ___"<<"      ___"<<"    __";
    cout<<endl<<std::setw(15)<<"/__  \\"<<"   /   \\"<<"    /  /"<<"   /  \\";
    cout<<endl<<std::setw(15)<<"/ /"<<"   || ||"<<"   /  /__"<<"  \\__/";
    cout<<endl<<std::setw(16)<<"    / /__"<<"  || ||"<<"   |_  _|"<<"  /  \\";
    cout<<endl<<std::setw(17)<<"\\____\\"<<"  \\__/"<<"     |_|"<<"   \\__/"<<endl;
    //scrive 2048 in ascii art
	
	sleep(3);
	system("cls");
		
	do{
		cout<<"2048 in C++"<<endl;
		cout<<endl<<std::setw(5)<<"Punteggio:	";
		textcolorRGB(255,255,255);
		cout<<risultato.punteggio<<endl;
		textcolor(DEFAULTCOLOR);
		aggiornaTable(table);//Esegue la ristampa della tavola dando l'illusione che si aggiorni
		do{
			tasto=getch();//Inserisce un tasto premuto nella variabile tasto!! getch(); serve per inserire direttamente un carattere
		}while(tasto!='w' && tasto!='a' && tasto!='s' && tasto!='d');
		cout<<endl;
		modificaTable(table,tasto,risultato.punteggio); 
		system("cls"); // elimina la tavola precedente sempre per dare l'impressione che questa si aggiorni
		randomGeneration(table);
		
		
		data=time(NULL);
		dataInfo=localtime(&data);
	}while(controlloTable(table) && controlloVittoria(table));
	
	if(!controlloVittoria(table)){
		cout<<"Hai Vinto!!"<<endl;
		risultato.letteraRisultato = 'V'; // V=vittoria
	}
	else{
		cout<<"Hai Perso!!"<<endl;
		risultato.letteraRisultato = 'S';// S=sconfitta
	}
	
	
	
	
	generaData(risultato,dataInfo);
	cout<<"Data:	"<<risultato.data<<endl;
	cout<<"Il tuo punteggio �:	"<<risultato.punteggio<<endl<<endl;
	cout<<"Premere invio per continuare:	";
	
	while(getchar()!='\n');
	fflush(stdout);
	fflush(stdin);
	system("cls");
	
	aggiornaPunteggi(filePunteggi,risultato);
	cout<<"[V] visualizzare lo storico dei punteggi"<<endl;
	cout<<"[R] resettare lo storico dei punteggi"<<endl;
	cout<<"    qualsiasi altro tasto per uscire:	";
	
    sleep(3);
	scelta=getch();
    
	if(toupper(scelta) == 'V'){
		system("cls");
		visualizzaPunteggi(filePunteggi);
		while(!kbhit());
	}
	else if(toupper(scelta) == 'R'){
		system("cls");
		resetFile(filePunteggi);
	}
    system("pause");
	return 0;
}
