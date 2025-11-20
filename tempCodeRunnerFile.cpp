#include <iostream>
#include <string>
#include <queue>
#include <iomanip>

using namespace std;

struct paciente
{
   string senha; 
   char prioridade;
   int hora_chegada;
   int tempo_atendimento;
};

queue<paciente> fila_vermelha;
queue<paciente> fila_amarela;
queue<paciente> fila_verde;
queue<paciente> fila_branca;

int TotalAtendidos = 0;
int atendidosVermelho = 0;
int atendidosAmarelo = 0;
int atendidosVerde = 0;
int atendidosBranco = 0;
int picolotacao = 0;
int tempoMaximoEspera = 0;

int char_test(int ch){ return ch > 127; }

int calcularEspera(int h1, int m1, int h2, int m2){
    return (h2*60+m2) - (h1*60+m1);
}

void atualizarPico(){
    int total = fila_vermelha.size() + fila_amarela.size() + fila_verde.size() + fila_branca.size();
    if(total > picolotacao) picolotacao = total;
}

// *** AQUI: adicionarPaciente movido para o começo ***
void adicionarPaciente(string senha, char prioridade, int hora_chegada, int tempo_atendimento)
{
    paciente novoPaciente = {senha, prioridade, hora_chegada, tempo_atendimento};

    switch(prioridade)
    {
        case 'V': fila_vermelha.push(novoPaciente); break;
        case 'A': fila_amarela.push(novoPaciente); break;
        case 'D': fila_verde.push(novoPaciente); break;
        case 'B': fila_branca.push(novoPaciente); break;
    }

    atualizarPico();
}

void atenderPaciente(int horaAtual , int minutosAtual)
{
    if(fila_vermelha.empty() && fila_amarela.empty() &&
       fila_verde.empty() && fila_branca.empty())
    {
        cout << setw(2) << setfill('0') << horaAtual << " "
             << setw(2) << setfill('0') << minutosAtual
             << " Sem pacientes aguardando atendimento" << endl;
        return;
    }

    paciente p;

    if(!fila_vermelha.empty()){
        p = fila_vermelha.front(); fila_vermelha.pop(); atendidosVermelho++;
    }
    else if(!fila_amarela.empty()){
        p = fila_amarela.front(); fila_amarela.pop(); atendidosAmarelo++;
    }
    else if(!fila_verde.empty()){
        p = fila_verde.front(); fila_verde.pop(); atendidosVerde++;
    }
    else{
        p = fila_branca.front(); fila_branca.pop(); atendidosBranco++;
    }

    TotalAtendidos++;

    int espera = calcularEspera(p.hora_chegada, p.tempo_atendimento, horaAtual, minutosAtual);
    if(espera > tempoMaximoEspera) tempoMaximoEspera = espera;
}

void exibirEstado()
{
    cout << "V:" << fila_vermelha.size()
         << " A:" << fila_amarela.size()
         << " D:" << fila_verde.size()
         << " B:" << fila_branca.size()
         << " | Atendidos:" << TotalAtendidos
         << endl;
}

void relatorioFinal()
{
    cout << "--- RELATORIO FINAL ---" << endl;
    cout << "Total atendidos: " << TotalAtendidos << endl;
    cout << "Por prioridade: V=" << atendidosVermelho
         << " A=" << atendidosAmarelo
         << " D=" << atendidosVerde
         << " B=" << atendidosBranco << endl;
    cout << "Pico de lotacao: " << picolotacao << endl;
    cout << "Espera maxima: " << tempoMaximoEspera << " min" << endl;
}

int main()
{
    char comando;

    while(cin >> comando)
    {
        if(comando == 'C'){
            string senha; char prior; int hh, mm;
            cin >> senha >> prior >> hh >> mm;
            adicionarPaciente(senha, prior, hh, mm);
        }
        else if(comando == 'A'){
            int hh, mm;
            cin >> hh >> mm;
            atenderPaciente(hh, mm);
        }
        else if(comando == 'D'){
            exibirEstado();
        }
        else if(comando == 'Q'){
            relatorioFinal();
            break;
        }
    }

    return 0;
}